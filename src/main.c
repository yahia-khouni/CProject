/**
 * @file main.c
 * @brief Entry point for Hospital Management System
 * 
 * Hospital Management System - Simplified Version
 */

#include <stdio.h>
#include <stdlib.h>
#include "hospital.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"

/* Function Prototypes */
void initialize_system(void);
void shutdown_system(void);
void create_sample_data(void);

/* ==================== MAIN ==================== */

int main(void) {
    initialize_system();
    
    int running = 1;
    while (running) {
        UserRole role = select_user_role();
        run_main_menu(role);
        
        clear_screen();
        printf("\n1. Switch Role\n");
        printf("0. Exit\n\n");
        int choice = read_int("Choice: ", 0, 1);
        
        if (choice == 0) {
            running = 0;
        }
    }
    
    shutdown_system();
    return 0;
}

/* ==================== SYSTEM FUNCTIONS ==================== */

void initialize_system(void) {
    clear_screen();
    printf("Starting Hospital Management System...\n\n");
    
    init_data_files();
    init_queue();
    
    int patients = load_patients();
    int doctors = load_doctors();
    int appointments = load_appointments();
    
    printf("Loaded: %d patients, %d doctors, %d appointments\n", 
           patients, doctors, appointments);
    
    // Create sample data if empty
    if (patients == 0 && doctors == 0) {
        printf("\nNo data found. Creating sample data...\n");
        create_sample_data();
    }
    
    printf("\n");
    print_success("System ready!");
    press_enter_to_continue();
}

void shutdown_system(void) {
    clear_screen();
    printf("Shutting down...\n\n");
    
    printf("Saving data...\n");
    save_all_data();
    
    printf("Freeing memory...\n");
    free_all_memory();
    
    printf("\nGoodbye!\n");
}

void create_sample_data(void) {
    // Sample doctors
    create_doctor("Ahmed", "Hassan", "General Medicine", "0551001001", 
                  "ahmed@hospital.com", "R101");
    create_doctor("Fatima", "Ali", "Pediatrics", "0551001002",
                  "fatima@hospital.com", "R102");
    create_doctor("Mohamed", "Omar", "Cardiology", "0551001003",
                  "mohamed@hospital.com", "R103");
    
    // Sample patients
    create_patient("NAT001", "Khalid", "Mohammed", "1985-03-15", 'M',
                   "0555100001", "123 Main St", "A+", "Wife-0555200001");
    create_patient("NAT002", "Aisha", "Abdullah", "1990-07-22", 'F',
                   "0555100002", "456 Oak Ave", "B+", "Husband-0555200002");
    
    save_all_data();
    printf("Sample data created.\n");
}
