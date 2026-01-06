/**
 * @file queue.c
 * @brief Waiting queue management function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "globals.h"
#include "utils.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"

/* ==================== Queue Initialization ==================== */

void init_waiting_queue(void) {
    waiting_queue.front = NULL;
    waiting_queue.rear = NULL;
    waiting_queue.count = 0;
}

void clear_waiting_queue(void) {
    QueueNode* current = waiting_queue.front;
    while (current != NULL) {
        QueueNode* next = current->next;
        free(current);
        current = next;
    }
    init_waiting_queue();
}

/* ==================== Queue Operations ==================== */

int enqueue_patient(int patient_id, int doctor_id, int appointment_id, int priority) {
    // Check if patient exists
    if (!patient_exists(patient_id)) {
        print_error("Patient not found.");
        return ERR_NOT_FOUND;
    }
    
    // Check if patient already in queue
    if (is_patient_in_queue(patient_id)) {
        print_error("Patient is already in the waiting queue.");
        return ERR_DUPLICATE;
    }
    
    // Create new node
    QueueNode* new_node = (QueueNode*)malloc(sizeof(QueueNode));
    if (new_node == NULL) {
        return ERR_MEMORY_ALLOC;
    }
    
    new_node->patient_id = patient_id;
    new_node->doctor_id = doctor_id;
    new_node->appointment_id = appointment_id;
    new_node->priority = priority;
    get_current_time(new_node->arrival_time);
    new_node->next = NULL;
    
    // Insert based on priority (lower number = higher priority)
    if (waiting_queue.front == NULL) {
        // Empty queue
        waiting_queue.front = new_node;
        waiting_queue.rear = new_node;
    } else if (priority < waiting_queue.front->priority) {
        // Insert at front
        new_node->next = waiting_queue.front;
        waiting_queue.front = new_node;
    } else {
        // Find insertion point
        QueueNode* current = waiting_queue.front;
        while (current->next != NULL && current->next->priority <= priority) {
            current = current->next;
        }
        
        new_node->next = current->next;
        current->next = new_node;
        
        if (new_node->next == NULL) {
            waiting_queue.rear = new_node;
        }
    }
    
    waiting_queue.count++;
    
    Patient* patient = search_patient_by_id(patient_id);
    print_success("Patient added to waiting queue!");
    printf("Patient: %s %s\n", patient->first_name, patient->last_name);
    printf("Position: %d\n", get_queue_position(patient_id));
    printf("Priority: %s\n", get_priority_name(priority));
    
    return SUCCESS;
}

int dequeue_patient(int* out_patient_id, int* out_doctor_id) {
    if (waiting_queue.front == NULL) {
        return ERR_QUEUE_EMPTY;
    }
    
    QueueNode* front = waiting_queue.front;
    *out_patient_id = front->patient_id;
    *out_doctor_id = front->doctor_id;
    
    waiting_queue.front = front->next;
    if (waiting_queue.front == NULL) {
        waiting_queue.rear = NULL;
    }
    
    free(front);
    waiting_queue.count--;
    
    return SUCCESS;
}

int check_in_patient(int appointment_id) {
    Appointment* appointment = search_appointment_by_id(appointment_id);
    if (appointment == NULL) {
        print_error("Appointment not found.");
        return ERR_NOT_FOUND;
    }
    
    if (strcmp(appointment->status, STATUS_SCHEDULED) != 0) {
        print_error("Appointment is not in scheduled status.");
        return ERR_INVALID_INPUT;
    }
    
    // Check if doctor is available
    if (!is_doctor_available(appointment->doctor_id)) {
        print_error("Doctor is not available.");
        return ERR_DOCTOR_UNAVAILABLE;
    }
    
    return enqueue_patient(appointment->patient_id, appointment->doctor_id,
                          appointment_id, PRIORITY_APPOINTMENT);
}

int check_in_walkin(int patient_id, int doctor_id) {
    if (!is_doctor_available(doctor_id)) {
        print_error("Doctor is not available.");
        return ERR_DOCTOR_UNAVAILABLE;
    }
    
    return enqueue_patient(patient_id, doctor_id, 0, PRIORITY_WALKIN);
}

int check_in_emergency(int patient_id, int doctor_id) {
    if (!is_doctor_available(doctor_id)) {
        print_error("Doctor is not available.");
        return ERR_DOCTOR_UNAVAILABLE;
    }
    
    return enqueue_patient(patient_id, doctor_id, 0, PRIORITY_EMERGENCY);
}

int remove_from_queue(int patient_id) {
    if (waiting_queue.front == NULL) {
        return ERR_NOT_FOUND;
    }
    
    QueueNode* current = waiting_queue.front;
    QueueNode* prev = NULL;
    
    while (current != NULL && current->patient_id != patient_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        return ERR_NOT_FOUND;
    }
    
    if (prev == NULL) {
        waiting_queue.front = current->next;
    } else {
        prev->next = current->next;
    }
    
    if (current == waiting_queue.rear) {
        waiting_queue.rear = prev;
    }
    
    free(current);
    waiting_queue.count--;
    
    return SUCCESS;
}

int prioritize_patient(int patient_id) {
    // First remove from current position
    QueueNode* current = waiting_queue.front;
    QueueNode* prev = NULL;
    
    while (current != NULL && current->patient_id != patient_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        return ERR_NOT_FOUND;
    }
    
    // Already at front
    if (prev == NULL) {
        current->priority = PRIORITY_EMERGENCY;
        return SUCCESS;
    }
    
    // Remove from current position
    prev->next = current->next;
    if (current == waiting_queue.rear) {
        waiting_queue.rear = prev;
    }
    
    // Move to front
    current->priority = PRIORITY_EMERGENCY;
    current->next = waiting_queue.front;
    waiting_queue.front = current;
    
    return SUCCESS;
}

/* ==================== Queue Query Operations ==================== */

int get_queue_position(int patient_id) {
    int position = 1;
    QueueNode* current = waiting_queue.front;
    
    while (current != NULL) {
        if (current->patient_id == patient_id) {
            return position;
        }
        position++;
        current = current->next;
    }
    
    return -1;  // Not found
}

int is_patient_in_queue(int patient_id) {
    return get_queue_position(patient_id) > 0;
}

int get_queue_length(void) {
    return waiting_queue.count;
}

int get_doctor_queue(int doctor_id, QueueNode** results, int max_results) {
    int count = 0;
    QueueNode* current = waiting_queue.front;
    
    while (current != NULL && count < max_results) {
        if (current->doctor_id == doctor_id) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

QueueNode* peek_queue(void) {
    return waiting_queue.front;
}

/* ==================== Queue Display Operations ==================== */

void display_waiting_room(void) {
    print_header("WAITING ROOM");
    
    if (waiting_queue.front == NULL) {
        printf("The waiting room is empty.\n");
        return;
    }
    
    printf("Patients in waiting room: %d\n\n", waiting_queue.count);
    printf("%-4s | %-20s | %-20s | %-10s | %-8s | %s\n",
           "Pos", "Patient", "Doctor", "Priority", "Arrived", "Appt ID");
    print_separator();
    
    int position = 1;
    QueueNode* current = waiting_queue.front;
    
    while (current != NULL) {
        Patient* patient = search_patient_by_id(current->patient_id);
        Doctor* doctor = search_doctor_by_id(current->doctor_id);
        
        char patient_name[50], doctor_name[50];
        
        if (patient) {
            snprintf(patient_name, sizeof(patient_name), "%s %s", 
                    patient->first_name, patient->last_name);
        } else {
            strcpy(patient_name, "Unknown");
        }
        
        if (doctor) {
            snprintf(doctor_name, sizeof(doctor_name), "Dr. %s %s", 
                    doctor->first_name, doctor->last_name);
        } else {
            strcpy(doctor_name, "Unknown");
        }
        
        printf("%-4d | %-20s | %-20s | %-10s | %-8s | %s\n",
               position,
               patient_name,
               doctor_name,
               get_priority_name(current->priority),
               current->arrival_time,
               current->appointment_id > 0 ? "Yes" : "Walk-in");
        
        position++;
        current = current->next;
    }
    
    print_separator();
}

void display_doctor_queue(int doctor_id) {
    Doctor* doctor = search_doctor_by_id(doctor_id);
    
    printf("\nWaiting for Dr. %s %s:\n",
           doctor ? doctor->first_name : "Unknown",
           doctor ? doctor->last_name : "");
    print_separator();
    
    QueueNode* results[50];
    int count = get_doctor_queue(doctor_id, results, 50);
    
    if (count == 0) {
        printf("No patients waiting.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        Patient* patient = search_patient_by_id(results[i]->patient_id);
        printf("%d. %s %s (%s) - Arrived: %s\n",
               i + 1,
               patient ? patient->first_name : "Unknown",
               patient ? patient->last_name : "",
               get_priority_name(results[i]->priority),
               results[i]->arrival_time);
    }
}

void display_queue_stats(void) {
    printf("\nQueue Statistics:\n");
    print_separator();
    
    int emergency = 0, appointment = 0, walkin = 0;
    QueueNode* current = waiting_queue.front;
    
    while (current != NULL) {
        switch (current->priority) {
            case PRIORITY_EMERGENCY: emergency++; break;
            case PRIORITY_APPOINTMENT: appointment++; break;
            case PRIORITY_WALKIN: walkin++; break;
        }
        current = current->next;
    }
    
    printf("Total patients waiting: %d\n", waiting_queue.count);
    printf("  Emergency: %d\n", emergency);
    printf("  With appointment: %d\n", appointment);
    printf("  Walk-ins: %d\n", walkin);
    
    if (waiting_queue.count > 0) {
        printf("Estimated wait for new patient: ~%d minutes\n", 
               estimate_wait_time(waiting_queue.count + 1));
    }
}

void waiting_room_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("WAITING ROOM MANAGEMENT");
        
        printf("1. View Waiting Room\n");
        printf("2. Check-in Patient (with Appointment)\n");
        printf("3. Check-in Walk-in Patient\n");
        printf("4. Check-in Emergency Patient\n");
        printf("5. Call Next Patient\n");
        printf("6. Remove Patient from Queue\n");
        printf("7. View Doctor's Queue\n");
        printf("0. Back to Main Menu\n\n");
        
        int choice = read_int("Enter choice: ", 0, 7);
        
        switch (choice) {
            case 1:
                display_waiting_room();
                display_queue_stats();
                press_enter_to_continue();
                break;
                
            case 2: {
                int appt_id = read_int("Enter Appointment ID: ", 1, 99999);
                check_in_patient(appt_id);
                press_enter_to_continue();
                break;
            }
            
            case 3: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                
                printf("\nAvailable Doctors:\n");
                Doctor* docs[MAX_DOCTORS];
                int doc_count = get_available_doctors(docs, MAX_DOCTORS);
                for (int i = 0; i < doc_count; i++) {
                    display_doctor_short(docs[i]);
                }
                
                int doctor_id = read_int("Enter Doctor ID: ", 1, 9999);
                check_in_walkin(patient_id, doctor_id);
                press_enter_to_continue();
                break;
            }
            
            case 4: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                
                printf("\nAvailable Doctors:\n");
                Doctor* docs[MAX_DOCTORS];
                int doc_count = get_available_doctors(docs, MAX_DOCTORS);
                for (int i = 0; i < doc_count; i++) {
                    display_doctor_short(docs[i]);
                }
                
                int doctor_id = read_int("Enter Doctor ID: ", 1, 9999);
                check_in_emergency(patient_id, doctor_id);
                press_enter_to_continue();
                break;
            }
            
            case 5: {
                int patient_id, doctor_id;
                if (dequeue_patient(&patient_id, &doctor_id) == SUCCESS) {
                    Patient* patient = search_patient_by_id(patient_id);
                    Doctor* doctor = search_doctor_by_id(doctor_id);
                    
                    print_success("Calling next patient!");
                    printf("\nPatient: %s %s\n",
                           patient ? patient->first_name : "Unknown",
                           patient ? patient->last_name : "");
                    printf("Please proceed to Room %s (Dr. %s %s)\n",
                           doctor ? doctor->room_number : "?",
                           doctor ? doctor->first_name : "Unknown",
                           doctor ? doctor->last_name : "");
                } else {
                    print_error("No patients in the waiting room.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 6: {
                int patient_id = read_int("Enter Patient ID to remove: ", 1, 99999);
                if (remove_from_queue(patient_id) == SUCCESS) {
                    print_success("Patient removed from queue.");
                } else {
                    print_error("Patient not found in queue.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 7: {
                int doctor_id = read_int("Enter Doctor ID: ", 1, 9999);
                display_doctor_queue(doctor_id);
                press_enter_to_continue();
                break;
            }
            
            case 0:
                running = 0;
                break;
        }
    }
}

/* ==================== Queue Utility ==================== */

const char* get_priority_name(int priority) {
    switch (priority) {
        case PRIORITY_EMERGENCY:    return "EMERGENCY";
        case PRIORITY_APPOINTMENT:  return "Appointment";
        case PRIORITY_WALKIN:       return "Walk-in";
        default:                    return "Unknown";
    }
}

int estimate_wait_time(int position) {
    // Assume average of 15 minutes per patient
    return (position - 1) * 15;
}
