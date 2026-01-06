/**
 * @file main.c
 * @brief Main entry point for Hospital Management System
 * 
 * Hospital/Clinic Appointment & Patient Records System
 * 
 * A comprehensive command-line system for managing hospital operations:
 * - Patient registration and management
 * - Doctor management and scheduling
 * - Appointment booking with conflict detection
 * - Visit history tracking
 * - Waiting room queue management
 * - Administrative reporting
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "structs.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"
#include "visit.h"
#include "schedule.h"
#include "queue.h"
#include "reports.h"
#include "menu.h"

/* ==================== Global Variable Definitions ==================== */

// Linked list heads
Patient* patient_list_head = NULL;
Doctor* doctor_list_head = NULL;
Appointment* appointment_list_head = NULL;
VisitRecord* visit_list_head = NULL;

// Waiting queue
WaitingQueue waiting_queue = {NULL, NULL, 0};

// ID counters
int next_patient_id = PATIENT_ID_START;
int next_doctor_id = DOCTOR_ID_START;
int next_appointment_id = APPOINTMENT_ID_START;
int next_visit_id = VISIT_ID_START;

// Current user
UserRole current_user_role = ROLE_RECEPTIONIST;
int current_doctor_id = 0;

// System state
int system_running = 1;
char current_date[MAX_DATE_LEN];

// Statistics
Statistics system_stats = {0, 0, 0, 0, 0, 0, 0};

/* ==================== Function Prototypes ==================== */

void initialize_system(void);
void shutdown_system(void);
void create_sample_data(void);

/* ==================== Main Function ==================== */

int main(void) {
    // Initialize the system
    initialize_system();
    
    // Main program loop
    while (system_running) {
        // Select user role
        UserRole role = select_user_role();
        
        // Run appropriate menu
        run_main_menu(role);
        
        // Ask if user wants to switch roles or exit
        clear_screen();
        printf("\n");
        print_separator();
        printf("Session ended.\n");
        printf("1. Switch to different role\n");
        printf("0. Exit system\n");
        print_separator();
        
        int choice = read_int("Enter choice: ", 0, 1);
        if (choice == 0) {
            system_running = 0;
        }
    }
    
    // Shutdown
    shutdown_system();
    
    return 0;
}

/* ==================== System Functions ==================== */

void initialize_system(void) {
    // Clear screen
    clear_screen();
    
    printf("Initializing Hospital Management System...\n\n");
    
    // Initialize data files and directories
    printf("[1/5] Creating data directories...\n");
    init_data_files();
    
    // Initialize waiting queue
    printf("[2/5] Initializing waiting queue...\n");
    init_waiting_queue();
    
    // Load existing data
    printf("[3/5] Loading patient data...\n");
    int patients_loaded = load_patients();
    if (patients_loaded >= 0) {
        printf("      Loaded %d patients\n", patients_loaded);
    }
    
    printf("[4/5] Loading doctor data...\n");
    int doctors_loaded = load_doctors();
    if (doctors_loaded >= 0) {
        printf("      Loaded %d doctors\n", doctors_loaded);
    }
    
    printf("[5/5] Loading appointments and visits...\n");
    int appts_loaded = load_appointments();
    if (appts_loaded >= 0) {
        printf("      Loaded %d appointments\n", appts_loaded);
    }
    
    int visits_loaded = load_visits();
    if (visits_loaded >= 0) {
        printf("      Loaded %d visit records\n", visits_loaded);
    }
    
    // Update ID counters based on loaded data
    update_id_counters();
    
    // Get current date
    get_current_date(current_date);
    
    // Update statistics
    system_stats.total_patients = get_patient_count();
    system_stats.total_doctors = get_doctor_count();
    system_stats.total_appointments = get_appointment_count();
    system_stats.total_visits = get_visit_count();
    
    // Check if this is first run (no data)
    if (patients_loaded <= 0 && doctors_loaded <= 0) {
        printf("\nNo existing data found. Creating sample data...\n");
        create_sample_data();
    }
    
    printf("\n");
    print_success("System initialized successfully!");
    printf("\nPress Enter to continue...");
    getchar();
}

void shutdown_system(void) {
    clear_screen();
    printf("\nShutting down Hospital Management System...\n\n");
    
    // Save all data
    printf("Saving data...\n");
    if (save_all_data() == SUCCESS) {
        printf("  Data saved successfully.\n");
    } else {
        printf("  Warning: Some data may not have been saved.\n");
    }
    
    // Free all allocated memory
    printf("Freeing memory...\n");
    free_all_memory();
    
    printf("\n");
    print_separator();
    printf("Thank you for using Hospital Management System!\n");
    printf("Goodbye.\n");
    print_separator();
}

void create_sample_data(void) {
    // Create sample doctors
    printf("  Creating sample doctors...\n");
    
    create_doctor("Ahmed", "Hassan", "General Medicine", "0551001001", 
                  "ahmed.hassan@hospital.com", "R101");
    create_doctor("Fatima", "Ali", "Pediatrics", "0551001002", 
                  "fatima.ali@hospital.com", "R102");
    create_doctor("Mohamed", "Omar", "Cardiology", "0551001003", 
                  "mohamed.omar@hospital.com", "R103");
    create_doctor("Sara", "Ibrahim", "Dermatology", "0551001004", 
                  "sara.ibrahim@hospital.com", "R104");
    
    // Create sample patients
    printf("  Creating sample patients...\n");
    
    create_patient("NAT001", "Khalid", "Mohammed", "1985-03-15", 'M',
                   "0555100001", "123 Main Street", "A+", "Wife-0555200001");
    create_patient("NAT002", "Aisha", "Abdullah", "1990-07-22", 'F',
                   "0555100002", "456 Oak Avenue", "B+", "Husband-0555200002");
    create_patient("NAT003", "Omar", "Salem", "1978-11-08", 'M',
                   "0555100003", "789 Pine Road", "O-", "Brother-0555200003");
    
    printf("  Sample data created successfully.\n");
    
    // Save the sample data
    save_all_data();
}
