/**
 * @file visit.c
 * @brief Visit record management function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "visit.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"

/* ==================== Visit Record CRUD Operations ==================== */

VisitRecord* create_visit_record(int appointment_id) {
    Appointment* appointment = search_appointment_by_id(appointment_id);
    if (appointment == NULL) {
        print_error("Appointment not found.");
        return NULL;
    }
    
    // Check if visit already exists for this appointment
    if (search_visit_by_appointment(appointment_id) != NULL) {
        print_error("Visit record already exists for this appointment.");
        return NULL;
    }
    
    Patient* patient = search_patient_by_id(appointment->patient_id);
    Doctor* doctor = search_doctor_by_id(appointment->doctor_id);
    
    print_header("CREATE VISIT RECORD");
    
    printf("Appointment ID: %d\n", appointment_id);
    printf("Patient: %s %s\n", 
           patient ? patient->first_name : "Unknown",
           patient ? patient->last_name : "");
    printf("Doctor: Dr. %s %s\n",
           doctor ? doctor->first_name : "Unknown",
           doctor ? doctor->last_name : "");
    printf("Date: %s\n\n", appointment->date);
    
    char symptoms[MAX_SYMPTOMS_LEN];
    char diagnosis[MAX_DIAGNOSIS_LEN];
    char prescription[MAX_PRESCRIPTION_LEN];
    char notes[MAX_NOTES_LEN];
    char follow_up_date[MAX_DATE_LEN] = "";
    int follow_up_needed = 0;
    
    // Symptoms
    printf("Enter Symptoms:\n");
    read_line(symptoms, MAX_SYMPTOMS_LEN);
    trim_string(symptoms);
    
    // Diagnosis
    printf("Enter Diagnosis:\n");
    read_line(diagnosis, MAX_DIAGNOSIS_LEN);
    trim_string(diagnosis);
    
    // Prescription
    printf("Enter Prescription:\n");
    read_line(prescription, MAX_PRESCRIPTION_LEN);
    trim_string(prescription);
    
    // Notes
    printf("Enter Additional Notes (optional):\n");
    read_line(notes, MAX_NOTES_LEN);
    trim_string(notes);
    
    // Follow-up
    char follow_up = read_char("Follow-up needed? (Y/N): ", "YNyn");
    if (follow_up == 'Y' || follow_up == 'y') {
        follow_up_needed = 1;
        printf("Enter Follow-up Date (YYYY-MM-DD): ");
        read_line(follow_up_date, MAX_DATE_LEN);
        trim_string(follow_up_date);
        
        if (!validate_date(follow_up_date)) {
            print_error("Invalid date format. Follow-up date not set.");
            follow_up_date[0] = '\0';
        }
    }
    
    VisitRecord* visit = add_visit_record(appointment_id, symptoms, diagnosis,
                                          prescription, notes, follow_up_needed,
                                          follow_up_date);
    
    if (visit != NULL) {
        // Mark appointment as completed
        complete_appointment(appointment_id);
        
        print_success("Visit record created successfully!");
        display_visit_record(visit);
    }
    
    return visit;
}

VisitRecord* add_visit_record(int appointment_id, const char* symptoms,
                              const char* diagnosis, const char* prescription,
                              const char* notes, int follow_up_needed,
                              const char* follow_up_date) {
    
    Appointment* appointment = search_appointment_by_id(appointment_id);
    if (appointment == NULL) {
        return NULL;
    }
    
    VisitRecord* visit = (VisitRecord*)malloc(sizeof(VisitRecord));
    if (visit == NULL) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    visit->visit_id = next_visit_id++;
    visit->appointment_id = appointment_id;
    visit->patient_id = appointment->patient_id;
    visit->doctor_id = appointment->doctor_id;
    safe_strcpy(visit->visit_date, appointment->date, MAX_DATE_LEN);
    safe_strcpy(visit->symptoms, symptoms, MAX_SYMPTOMS_LEN);
    safe_strcpy(visit->diagnosis, diagnosis, MAX_DIAGNOSIS_LEN);
    safe_strcpy(visit->prescription, prescription, MAX_PRESCRIPTION_LEN);
    safe_strcpy(visit->notes, notes ? notes : "", MAX_NOTES_LEN);
    visit->follow_up_needed = follow_up_needed;
    safe_strcpy(visit->follow_up_date, follow_up_date ? follow_up_date : "", MAX_DATE_LEN);
    visit->next = NULL;
    
    add_visit_to_list(visit);
    
    if (save_visits() != SUCCESS) {
        print_error("Warning: Failed to save visit record to file.");
    }
    
    system_stats.total_visits++;
    
    return visit;
}

int update_visit_notes(int visit_id) {
    VisitRecord* visit = search_visit_by_id(visit_id);
    if (visit == NULL) {
        print_error("Visit record not found.");
        return ERR_NOT_FOUND;
    }
    
    print_header("UPDATE VISIT NOTES");
    display_visit_record(visit);
    
    printf("\nLeave field empty to keep current value.\n\n");
    
    char buffer[MAX_NOTES_LEN];
    
    // Diagnosis
    printf("Current Diagnosis: %s\n", visit->diagnosis);
    printf("New Diagnosis: ");
    read_line(buffer, MAX_DIAGNOSIS_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(visit->diagnosis, buffer, MAX_DIAGNOSIS_LEN);
    }
    
    // Prescription
    printf("Current Prescription: %s\n", visit->prescription);
    printf("New Prescription: ");
    read_line(buffer, MAX_PRESCRIPTION_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(visit->prescription, buffer, MAX_PRESCRIPTION_LEN);
    }
    
    // Notes
    printf("Current Notes: %s\n", visit->notes);
    printf("New Notes: ");
    read_line(buffer, MAX_NOTES_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(visit->notes, buffer, MAX_NOTES_LEN);
    }
    
    // Follow-up
    char follow_up = read_char("Update follow-up status? (Y/N): ", "YNyn");
    if (follow_up == 'Y' || follow_up == 'y') {
        char need_follow = read_char("Follow-up needed? (Y/N): ", "YNyn");
        visit->follow_up_needed = (need_follow == 'Y' || need_follow == 'y') ? 1 : 0;
        
        if (visit->follow_up_needed) {
            printf("Enter Follow-up Date (YYYY-MM-DD): ");
            read_line(buffer, MAX_DATE_LEN);
            trim_string(buffer);
            if (validate_date(buffer)) {
                safe_strcpy(visit->follow_up_date, buffer, MAX_DATE_LEN);
            }
        } else {
            visit->follow_up_date[0] = '\0';
        }
    }
    
    if (save_visits() != SUCCESS) {
        print_error("Failed to save changes.");
        return ERR_FILE_WRITE;
    }
    
    print_success("Visit notes updated successfully!");
    
    return SUCCESS;
}

int delete_visit_record(int visit_id) {
    if (visit_list_head == NULL) {
        return ERR_NOT_FOUND;
    }
    
    VisitRecord* current = visit_list_head;
    VisitRecord* prev = NULL;
    
    while (current != NULL && current->visit_id != visit_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        return ERR_NOT_FOUND;
    }
    
    if (prev == NULL) {
        visit_list_head = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    system_stats.total_visits--;
    
    return save_visits();
}

/* ==================== Visit Record Search Operations ==================== */

VisitRecord* search_visit_by_id(int visit_id) {
    VisitRecord* current = visit_list_head;
    while (current != NULL) {
        if (current->visit_id == visit_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

VisitRecord* search_visit_by_appointment(int appointment_id) {
    VisitRecord* current = visit_list_head;
    while (current != NULL) {
        if (current->appointment_id == appointment_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int get_patient_history(int patient_id, VisitRecord** results, int max_results) {
    int count = 0;
    VisitRecord* current = visit_list_head;
    
    while (current != NULL && count < max_results) {
        if (current->patient_id == patient_id) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_visits_by_doctor(int doctor_id, VisitRecord** results, int max_results) {
    int count = 0;
    VisitRecord* current = visit_list_head;
    
    while (current != NULL && count < max_results) {
        if (current->doctor_id == doctor_id) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_visits_by_date_range(const char* start_date, const char* end_date,
                             VisitRecord** results, int max_results) {
    int count = 0;
    VisitRecord* current = visit_list_head;
    
    while (current != NULL && count < max_results) {
        if (compare_dates(current->visit_date, start_date) >= 0 &&
            compare_dates(current->visit_date, end_date) <= 0) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_pending_followups(VisitRecord** results, int max_results) {
    int count = 0;
    VisitRecord* current = visit_list_head;
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    while (current != NULL && count < max_results) {
        if (current->follow_up_needed && 
            !is_empty_string(current->follow_up_date) &&
            compare_dates(current->follow_up_date, today) <= 0) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

/* ==================== Visit Record Display Operations ==================== */

void display_visit_record(const VisitRecord* visit) {
    if (visit == NULL) return;
    
    Patient* patient = search_patient_by_id(visit->patient_id);
    Doctor* doctor = search_doctor_by_id(visit->doctor_id);
    
    print_separator();
    printf("Visit ID:        %d\n", visit->visit_id);
    printf("Appointment ID:  %d\n", visit->appointment_id);
    printf("Date:            %s\n", visit->visit_date);
    printf("Patient:         %s %s (ID: %d)\n",
           patient ? patient->first_name : "Unknown",
           patient ? patient->last_name : "",
           visit->patient_id);
    printf("Doctor:          Dr. %s %s (ID: %d)\n",
           doctor ? doctor->first_name : "Unknown",
           doctor ? doctor->last_name : "",
           visit->doctor_id);
    print_separator();
    printf("Symptoms:\n  %s\n\n", visit->symptoms);
    printf("Diagnosis:\n  %s\n\n", visit->diagnosis);
    printf("Prescription:\n  %s\n\n", visit->prescription);
    if (!is_empty_string(visit->notes)) {
        printf("Notes:\n  %s\n\n", visit->notes);
    }
    printf("Follow-up:       %s\n", visit->follow_up_needed ? "Yes" : "No");
    if (visit->follow_up_needed && !is_empty_string(visit->follow_up_date)) {
        printf("Follow-up Date:  %s\n", visit->follow_up_date);
    }
    print_separator();
}

void display_visit_short(const VisitRecord* visit) {
    if (visit == NULL) return;
    
    printf("ID: %-5d | Date: %s | Diagnosis: %.30s%s\n",
           visit->visit_id,
           visit->visit_date,
           visit->diagnosis,
           strlen(visit->diagnosis) > 30 ? "..." : "");
}

void display_patient_history(int patient_id) {
    Patient* patient = search_patient_by_id(patient_id);
    if (patient == NULL) {
        print_error("Patient not found.");
        return;
    }
    
    print_header("PATIENT MEDICAL HISTORY");
    
    printf("Patient: %s %s (ID: %d)\n", patient->first_name, patient->last_name, patient_id);
    printf("DOB: %s | Blood Type: %s | Gender: %c\n",
           patient->date_of_birth, patient->blood_type, patient->gender);
    print_separator();
    
    VisitRecord* results[100];
    int count = get_patient_history(patient_id, results, 100);
    
    if (count == 0) {
        printf("No visit records found.\n");
        return;
    }
    
    // Sort by date (most recent first)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (compare_dates(results[j]->visit_date, results[j + 1]->visit_date) < 0) {
                VisitRecord* temp = results[j];
                results[j] = results[j + 1];
                results[j + 1] = temp;
            }
        }
    }
    
    printf("\nMedical History (%d visits):\n", count);
    print_separator();
    
    for (int i = 0; i < count; i++) {
        Doctor* doctor = search_doctor_by_id(results[i]->doctor_id);
        
        printf("\n[%d] Visit on %s with Dr. %s %s\n",
               i + 1,
               results[i]->visit_date,
               doctor ? doctor->first_name : "Unknown",
               doctor ? doctor->last_name : "");
        printf("    Symptoms: %s\n", results[i]->symptoms);
        printf("    Diagnosis: %s\n", results[i]->diagnosis);
        printf("    Prescription: %s\n", results[i]->prescription);
        if (results[i]->follow_up_needed) {
            printf("    Follow-up: %s\n", results[i]->follow_up_date);
        }
    }
}

void visit_record_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("VISIT RECORDS MANAGEMENT");
        
        printf("1. Add Visit Notes (Complete Appointment)\n");
        printf("2. View Visit Record\n");
        printf("3. Update Visit Notes\n");
        printf("4. View Patient History\n");
        printf("5. View Pending Follow-ups\n");
        printf("0. Back to Main Menu\n\n");
        
        int choice = read_int("Enter choice: ", 0, 5);
        
        switch (choice) {
            case 1: {
                int appt_id = read_int("Enter Appointment ID: ", 1, 99999);
                create_visit_record(appt_id);
                press_enter_to_continue();
                break;
            }
            
            case 2: {
                int visit_id = read_int("Enter Visit ID: ", 1, 99999);
                VisitRecord* visit = search_visit_by_id(visit_id);
                if (visit != NULL) {
                    display_visit_record(visit);
                } else {
                    print_error("Visit record not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 3: {
                int visit_id = read_int("Enter Visit ID to update: ", 1, 99999);
                update_visit_notes(visit_id);
                press_enter_to_continue();
                break;
            }
            
            case 4: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                display_patient_history(patient_id);
                press_enter_to_continue();
                break;
            }
            
            case 5: {
                VisitRecord* results[100];
                int count = get_pending_followups(results, 100);
                
                printf("\nPending Follow-ups:\n");
                print_separator();
                
                if (count == 0) {
                    printf("No pending follow-ups.\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        Patient* p = search_patient_by_id(results[i]->patient_id);
                        printf("Patient: %s %s | Follow-up Date: %s | Visit ID: %d\n",
                               p ? p->first_name : "Unknown",
                               p ? p->last_name : "",
                               results[i]->follow_up_date,
                               results[i]->visit_id);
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

/* ==================== Visit Record Utility Operations ==================== */

int visit_exists(int visit_id) {
    return search_visit_by_id(visit_id) != NULL;
}

int get_visit_count(void) {
    int count = 0;
    VisitRecord* current = visit_list_head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void add_visit_to_list(VisitRecord* visit) {
    if (visit == NULL) return;
    
    visit->next = NULL;
    
    if (visit_list_head == NULL) {
        visit_list_head = visit;
    } else {
        VisitRecord* current = visit_list_head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = visit;
    }
}

int generate_patient_history_report(int patient_id, char* buffer, int buffer_size) {
    Patient* patient = search_patient_by_id(patient_id);
    if (patient == NULL) {
        return 0;
    }
    
    int len = 0;
    
    len += snprintf(buffer + len, buffer_size - len,
                   "========================================\n"
                   "PATIENT MEDICAL HISTORY REPORT\n"
                   "========================================\n\n");
    
    len += snprintf(buffer + len, buffer_size - len,
                   "Patient Information:\n"
                   "  Name: %s %s\n"
                   "  ID: %d\n"
                   "  DOB: %s\n"
                   "  Blood Type: %s\n"
                   "  Phone: %s\n\n",
                   patient->first_name, patient->last_name,
                   patient->patient_id,
                   patient->date_of_birth,
                   patient->blood_type,
                   patient->phone);
    
    VisitRecord* results[100];
    int count = get_patient_history(patient_id, results, 100);
    
    len += snprintf(buffer + len, buffer_size - len,
                   "Visit History (%d visits):\n"
                   "----------------------------------------\n\n",
                   count);
    
    for (int i = 0; i < count && len < buffer_size - 500; i++) {
        Doctor* doctor = search_doctor_by_id(results[i]->doctor_id);
        
        len += snprintf(buffer + len, buffer_size - len,
                       "Visit #%d - %s\n"
                       "  Doctor: Dr. %s %s\n"
                       "  Symptoms: %s\n"
                       "  Diagnosis: %s\n"
                       "  Prescription: %s\n",
                       i + 1,
                       results[i]->visit_date,
                       doctor ? doctor->first_name : "Unknown",
                       doctor ? doctor->last_name : "",
                       results[i]->symptoms,
                       results[i]->diagnosis,
                       results[i]->prescription);
        
        if (!is_empty_string(results[i]->notes)) {
            len += snprintf(buffer + len, buffer_size - len,
                           "  Notes: %s\n", results[i]->notes);
        }
        
        len += snprintf(buffer + len, buffer_size - len, "\n");
    }
    
    return len;
}
