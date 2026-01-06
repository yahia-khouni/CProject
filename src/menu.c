/**
 * @file menu.c
 * @brief Menu and user interface function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"
#include "visit.h"
#include "queue.h"
#include "schedule.h"
#include "reports.h"

/* ==================== Role Selection ==================== */

UserRole select_user_role(void) {
    display_welcome();
    
    printf("\nSelect User Role:\n");
    print_separator();
    printf("1. Receptionist\n");
    printf("   - Register patients\n");
    printf("   - Book/Cancel appointments\n");
    printf("   - Manage waiting queue\n\n");
    
    printf("2. Doctor\n");
    printf("   - View schedule\n");
    printf("   - Access patient history\n");
    printf("   - Add visit notes\n\n");
    
    printf("3. Administrator\n");
    printf("   - Full system access\n");
    printf("   - Manage doctors\n");
    printf("   - Generate reports\n");
    print_separator();
    
    int choice = read_int("Enter your role (1-3): ", 1, 3);
    
    UserRole role = (UserRole)choice;
    current_user_role = role;
    
    // If doctor role, select which doctor
    if (role == ROLE_DOCTOR) {
        list_all_doctors();
        current_doctor_id = read_int("Enter your Doctor ID: ", 1, 9999);
        
        Doctor* doc = search_doctor_by_id(current_doctor_id);
        if (doc == NULL) {
            print_error("Doctor ID not found. Defaulting to receptionist role.");
            role = ROLE_RECEPTIONIST;
            current_user_role = ROLE_RECEPTIONIST;
        } else {
            printf("\nWelcome, Dr. %s %s!\n", doc->first_name, doc->last_name);
        }
    }
    
    return role;
}

void display_welcome(void) {
    clear_screen();
    printf("\n");
    printf("  ╔════════════════════════════════════════════════════════╗\n");
    printf("  ║                                                        ║\n");
    printf("  ║      🏥 HOSPITAL MANAGEMENT SYSTEM 🏥                  ║\n");
    printf("  ║                                                        ║\n");
    printf("  ║   Patient Records & Appointment Scheduling System      ║\n");
    printf("  ║                                                        ║\n");
    printf("  ╚════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    display_datetime_header();
}

/* ==================== Main Menus ==================== */

void run_main_menu(UserRole role) {
    switch (role) {
        case ROLE_RECEPTIONIST:
            receptionist_menu();
            break;
        case ROLE_DOCTOR:
            doctor_menu();
            break;
        case ROLE_ADMIN:
            admin_menu();
            break;
    }
}

void receptionist_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("RECEPTIONIST DASHBOARD");
        display_role_header(ROLE_RECEPTIONIST);
        
        printf("\n=== PATIENT SERVICES ===\n");
        printf("1. Register New Patient\n");
        printf("2. Search Patient\n");
        printf("3. Update Patient Information\n");
        
        printf("\n=== APPOINTMENTS ===\n");
        printf("4. Book Appointment\n");
        printf("5. Cancel Appointment\n");
        printf("6. View Today's Appointments\n");
        
        printf("\n=== WAITING ROOM ===\n");
        printf("7. Check-in Patient\n");
        printf("8. View Waiting Room\n");
        printf("9. Call Next Patient\n");
        
        printf("\n=== OTHER ===\n");
        printf("10. View Doctor Schedules\n");
        printf("0. Logout / Exit\n\n");
        
        int choice = read_int("Enter choice: ", 0, 10);
        
        switch (choice) {
            case 1:
                register_patient();
                press_enter_to_continue();
                break;
                
            case 2:
                patient_search_menu();
                press_enter_to_continue();
                break;
                
            case 3: {
                int patient_id = read_int("Enter Patient ID to update: ", 1, 99999);
                update_patient(patient_id);
                press_enter_to_continue();
                break;
            }
            
            case 4:
                book_appointment();
                press_enter_to_continue();
                break;
                
            case 5: {
                int appt_id = read_int("Enter Appointment ID to cancel: ", 1, 99999);
                Appointment* appt = search_appointment_by_id(appt_id);
                if (appt) {
                    display_appointment(appt);
                    char confirm = read_char("Confirm cancellation? (Y/N): ", "YNyn");
                    if (confirm == 'Y' || confirm == 'y') {
                        cancel_appointment(appt_id);
                    }
                } else {
                    print_error("Appointment not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 6: {
                Appointment* results[100];
                int count = get_todays_appointments(results, 100);
                char today[MAX_DATE_LEN];
                get_current_date(today);
                
                printf("\nToday's Appointments (%s):\n", today);
                print_separator();
                
                if (count == 0) {
                    printf("No appointments for today.\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        display_appointment_short(results[i]);
                    }
                }
                press_enter_to_continue();
                break;
            }
            
            case 7: {
                printf("\nCheck-in Options:\n");
                printf("1. Check-in with Appointment\n");
                printf("2. Walk-in Patient\n");
                printf("3. Emergency\n");
                
                int check_type = read_int("Select option: ", 1, 3);
                
                if (check_type == 1) {
                    int appt_id = read_int("Enter Appointment ID: ", 1, 99999);
                    check_in_patient(appt_id);
                } else {
                    int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                    
                    printf("\nAvailable Doctors:\n");
                    Doctor* docs[MAX_DOCTORS];
                    int doc_count = get_available_doctors(docs, MAX_DOCTORS);
                    for (int i = 0; i < doc_count; i++) {
                        display_doctor_short(docs[i]);
                    }
                    
                    int doctor_id = read_int("Enter Doctor ID: ", 1, 9999);
                    
                    if (check_type == 2) {
                        check_in_walkin(patient_id, doctor_id);
                    } else {
                        check_in_emergency(patient_id, doctor_id);
                    }
                }
                press_enter_to_continue();
                break;
            }
            
            case 8:
                display_waiting_room();
                display_queue_stats();
                press_enter_to_continue();
                break;
                
            case 9: {
                int patient_id, doctor_id;
                if (dequeue_patient(&patient_id, &doctor_id) == SUCCESS) {
                    Patient* patient = search_patient_by_id(patient_id);
                    Doctor* doctor = search_doctor_by_id(doctor_id);
                    
                    print_success("CALLING NEXT PATIENT");
                    printf("\n╔══════════════════════════════════════╗\n");
                    printf("║  Patient: %-26s ║\n", 
                           patient ? patient->last_name : "Unknown");
                    printf("║  Please proceed to Room: %-11s ║\n",
                           doctor ? doctor->room_number : "?");
                    printf("║  Doctor: Dr. %-23s ║\n",
                           doctor ? doctor->last_name : "Unknown");
                    printf("╚══════════════════════════════════════╝\n");
                } else {
                    print_error("No patients in waiting room.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 10: {
                char date[MAX_DATE_LEN];
                printf("Enter Date (YYYY-MM-DD) or press Enter for today: ");
                read_line(date, MAX_DATE_LEN);
                trim_string(date);
                
                if (is_empty_string(date)) {
                    get_current_date(date);
                }
                
                if (validate_date(date)) {
                    display_all_schedules(date);
                } else {
                    print_error("Invalid date format.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 0:
                if (confirm_exit()) {
                    running = 0;
                }
                break;
        }
    }
}

void doctor_menu(void) {
    int running = 1;
    Doctor* my_doctor = search_doctor_by_id(current_doctor_id);
    
    while (running) {
        print_header("DOCTOR DASHBOARD");
        
        if (my_doctor) {
            printf("Dr. %s %s | %s | Room %s\n",
                   my_doctor->first_name, my_doctor->last_name,
                   my_doctor->specialty, my_doctor->room_number);
        }
        display_datetime_header();
        
        printf("\n=== MY SCHEDULE ===\n");
        printf("1. View Today's Schedule\n");
        printf("2. View Schedule by Date\n");
        printf("3. View My Waiting Queue\n");
        
        printf("\n=== PATIENT CARE ===\n");
        printf("4. View Patient History\n");
        printf("5. Add Visit Notes (Complete Appointment)\n");
        printf("6. Update Visit Notes\n");
        
        printf("\n=== APPOINTMENTS ===\n");
        printf("7. View Appointment Details\n");
        printf("8. Mark Appointment as No-Show\n");
        
        printf("\n0. Logout / Exit\n\n");
        
        int choice = read_int("Enter choice: ", 0, 8);
        
        switch (choice) {
            case 1: {
                char today[MAX_DATE_LEN];
                get_current_date(today);
                display_doctor_schedule(current_doctor_id, today);
                list_doctor_appointments(current_doctor_id, today);
                press_enter_to_continue();
                break;
            }
            
            case 2: {
                char date[MAX_DATE_LEN];
                printf("Enter Date (YYYY-MM-DD): ");
                read_line(date, MAX_DATE_LEN);
                trim_string(date);
                
                if (validate_date(date)) {
                    display_doctor_schedule(current_doctor_id, date);
                    list_doctor_appointments(current_doctor_id, date);
                } else {
                    print_error("Invalid date format.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 3:
                display_doctor_queue(current_doctor_id);
                press_enter_to_continue();
                break;
                
            case 4: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                display_patient_history(patient_id);
                press_enter_to_continue();
                break;
            }
            
            case 5: {
                int appt_id = read_int("Enter Appointment ID: ", 1, 99999);
                create_visit_record(appt_id);
                press_enter_to_continue();
                break;
            }
            
            case 6: {
                int visit_id = read_int("Enter Visit ID: ", 1, 99999);
                update_visit_notes(visit_id);
                press_enter_to_continue();
                break;
            }
            
            case 7: {
                int appt_id = read_int("Enter Appointment ID: ", 1, 99999);
                Appointment* appt = search_appointment_by_id(appt_id);
                if (appt) {
                    display_appointment(appt);
                } else {
                    print_error("Appointment not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 8: {
                int appt_id = read_int("Enter Appointment ID: ", 1, 99999);
                if (mark_no_show(appt_id) == SUCCESS) {
                    print_success("Appointment marked as no-show.");
                } else {
                    print_error("Failed to update appointment.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 0:
                if (confirm_exit()) {
                    running = 0;
                }
                break;
        }
    }
}

void admin_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("ADMINISTRATOR DASHBOARD");
        display_role_header(ROLE_ADMIN);
        
        printf("\n=== MANAGEMENT ===\n");
        printf("1. Patient Management\n");
        printf("2. Doctor Management\n");
        printf("3. Appointment Management\n");
        printf("4. Visit Records\n");
        printf("5. Waiting Room\n");
        
        printf("\n=== REPORTS ===\n");
        printf("6. Reports & Statistics\n");
        printf("7. Today's Report\n");
        printf("8. System Overview\n");
        
        printf("\n=== SYSTEM ===\n");
        printf("9. Save All Data\n");
        printf("0. Logout / Exit\n\n");
        
        int choice = read_int("Enter choice: ", 0, 9);
        
        switch (choice) {
            case 1:
                patient_management_menu();
                break;
                
            case 2:
                doctor_management_menu();
                break;
                
            case 3:
                appointment_management_menu();
                break;
                
            case 4:
                visit_record_menu();
                break;
                
            case 5:
                waiting_room_menu();
                break;
                
            case 6:
                reports_menu();
                break;
                
            case 7:
                generate_today_report();
                press_enter_to_continue();
                break;
                
            case 8:
                display_system_statistics();
                press_enter_to_continue();
                break;
                
            case 9:
                if (save_all_data() == SUCCESS) {
                    print_success("All data saved successfully!");
                } else {
                    print_error("Error saving data.");
                }
                press_enter_to_continue();
                break;
                
            case 0:
                if (confirm_exit()) {
                    running = 0;
                }
                break;
        }
    }
}

/* ==================== Sub-Menus ==================== */

void patient_management_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("PATIENT MANAGEMENT");
        
        printf("1. Register New Patient\n");
        printf("2. Search Patient\n");
        printf("3. Update Patient\n");
        printf("4. List All Patients\n");
        printf("5. View Patient History\n");
        printf("6. Patient Summary\n");
        printf("7. Delete Patient\n");
        printf("0. Back\n\n");
        
        int choice = read_int("Enter choice: ", 0, 7);
        
        switch (choice) {
            case 1:
                register_patient();
                press_enter_to_continue();
                break;
                
            case 2:
                patient_search_menu();
                press_enter_to_continue();
                break;
                
            case 3: {
                int id = read_int("Enter Patient ID: ", 1, 99999);
                update_patient(id);
                press_enter_to_continue();
                break;
            }
            
            case 4:
                list_all_patients();
                press_enter_to_continue();
                break;
                
            case 5: {
                int id = read_int("Enter Patient ID: ", 1, 99999);
                display_patient_history(id);
                press_enter_to_continue();
                break;
            }
            
            case 6: {
                int id = read_int("Enter Patient ID: ", 1, 99999);
                generate_patient_summary(id);
                press_enter_to_continue();
                break;
            }
            
            case 7: {
                int id = read_int("Enter Patient ID to delete: ", 1, 99999);
                Patient* p = search_patient_by_id(id);
                if (p) {
                    display_patient(p);
                    char confirm = read_char("Are you sure? (Y/N): ", "YNyn");
                    if (confirm == 'Y' || confirm == 'y') {
                        if (delete_patient(id) == SUCCESS) {
                            print_success("Patient deleted.");
                        } else {
                            print_error("Failed to delete patient.");
                        }
                    }
                } else {
                    print_error("Patient not found.");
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

void quick_actions_menu(void) {
    printf("\n=== QUICK ACTIONS ===\n");
    printf("Today's Queue: %d patients waiting\n", get_queue_length());
    
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    Appointment* results[100];
    int today_appts = get_appointments_by_date(today, results, 100);
    printf("Today's Appointments: %d\n", today_appts);
}

/* ==================== Helper Functions ==================== */

void display_datetime_header(void) {
    char date[MAX_DATE_LEN], time[MAX_TIME_LEN];
    get_current_date(date);
    get_current_time(time);
    printf("Date: %s | Time: %s\n", date, time);
}

void display_role_header(UserRole role) {
    printf("Logged in as: %s\n", get_role_name(role));
    display_datetime_header();
    
    // Quick stats
    printf("\nQuick Stats: ");
    printf("Patients: %d | Doctors: %d | Queue: %d\n",
           get_patient_count(), get_doctor_count(), get_queue_length());
}

const char* get_role_name(UserRole role) {
    switch (role) {
        case ROLE_RECEPTIONIST: return "Receptionist";
        case ROLE_DOCTOR:       return "Doctor";
        case ROLE_ADMIN:        return "Administrator";
        default:                return "Unknown";
    }
}

int confirm_exit(void) {
    char confirm = read_char("\nSave data and exit? (Y/N): ", "YNyn");
    return (confirm == 'Y' || confirm == 'y');
}
