/**
 * @file reports.c
 * @brief Report generation function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reports.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"
#include "visit.h"
#include "schedule.h"

/* ==================== Daily Reports ==================== */

void generate_daily_report(const char* date) {
    print_header("DAILY REPORT");
    printf("Date: %s\n", date);
    print_separator();
    
    // Get appointments for the day
    Appointment* appointments[100];
    int appt_count = get_appointments_by_date(date, appointments, 100);
    
    int scheduled = 0, completed = 0, cancelled = 0, no_show = 0;
    
    for (int i = 0; i < appt_count; i++) {
        if (strcmp(appointments[i]->status, STATUS_SCHEDULED) == 0) scheduled++;
        else if (strcmp(appointments[i]->status, STATUS_COMPLETED) == 0) completed++;
        else if (strcmp(appointments[i]->status, STATUS_CANCELLED) == 0) cancelled++;
        else if (strcmp(appointments[i]->status, STATUS_NO_SHOW) == 0) no_show++;
    }
    
    printf("\nAPPOINTMENT SUMMARY:\n");
    printf("  Total Appointments: %d\n", appt_count);
    printf("  Scheduled: %d\n", scheduled);
    printf("  Completed: %d\n", completed);
    printf("  Cancelled: %d\n", cancelled);
    printf("  No-Shows: %d\n", no_show);
    
    // Doctor workload
    printf("\nDOCTOR WORKLOAD:\n");
    print_separator();
    
    Doctor* current_doc = doctor_list_head;
    while (current_doc != NULL) {
        if (current_doc->is_available) {
            int booked = count_booked_slots(current_doc->doctor_id, date);
            printf("Dr. %-15s %-15s: %2d/%d slots (%3d%% occupancy)\n",
                   current_doc->first_name,
                   current_doc->last_name,
                   booked, MAX_TIME_SLOTS,
                   (booked * 100) / MAX_TIME_SLOTS);
        }
        current_doc = current_doc->next;
    }
    
    // List scheduled appointments
    printf("\nSCHEDULED APPOINTMENTS:\n");
    print_separator();
    
    if (scheduled == 0) {
        printf("No scheduled appointments for this date.\n");
    } else {
        for (int i = 0; i < appt_count; i++) {
            if (strcmp(appointments[i]->status, STATUS_SCHEDULED) == 0) {
                char start[MAX_TIME_LEN], end[MAX_TIME_LEN];
                get_slot_times(appointments[i]->time_slot, start, end);
                
                Patient* p = search_patient_by_id(appointments[i]->patient_id);
                Doctor* d = search_doctor_by_id(appointments[i]->doctor_id);
                
                printf("%s-%s | Dr. %-10s | %-15s %s | %s\n",
                       start, end,
                       d ? d->last_name : "?",
                       p ? p->first_name : "?",
                       p ? p->last_name : "",
                       appointments[i]->reason);
            }
        }
    }
    
    // Save report to file
    char report_content[8192];
    int len = 0;
    
    len += snprintf(report_content + len, sizeof(report_content) - len,
                   "DAILY REPORT - %s\n", date);
    len += snprintf(report_content + len, sizeof(report_content) - len,
                   "======================================\n\n");
    len += snprintf(report_content + len, sizeof(report_content) - len,
                   "Appointments: %d (Completed: %d, Cancelled: %d, No-show: %d)\n\n",
                   appt_count, completed, cancelled, no_show);
    
    write_daily_report(date, report_content);
}

void generate_today_report(void) {
    char today[MAX_DATE_LEN];
    get_current_date(today);
    generate_daily_report(today);
}

/* ==================== Patient Reports ==================== */

int export_patient_history_report(int patient_id) {
    char report[16384];
    int len = generate_patient_history_report(patient_id, report, sizeof(report));
    
    if (len == 0) {
        print_error("Failed to generate report or patient not found.");
        return ERR_NOT_FOUND;
    }
    
    int result = export_patient_history(patient_id, report);
    
    if (result == SUCCESS) {
        print_success("Patient history exported successfully!");
        printf("File: data/hospital_data/reports/patient_history_%d.txt\n", patient_id);
    }
    
    return result;
}

void generate_patient_summary(int patient_id) {
    Patient* patient = search_patient_by_id(patient_id);
    if (patient == NULL) {
        print_error("Patient not found.");
        return;
    }
    
    print_header("PATIENT SUMMARY");
    
    // Patient info
    printf("Patient: %s %s (ID: %d)\n", patient->first_name, patient->last_name, patient_id);
    printf("DOB: %s | Blood Type: %s | Gender: %c\n",
           patient->date_of_birth, patient->blood_type, patient->gender);
    printf("Phone: %s\n", patient->phone);
    printf("Registered: %s\n", patient->registration_date);
    print_separator();
    
    // Appointment stats
    Appointment* appts[100];
    int appt_count = get_appointments_by_patient(patient_id, appts, 100);
    
    int completed = 0, cancelled = 0, no_show = 0, upcoming = 0;
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    for (int i = 0; i < appt_count; i++) {
        if (strcmp(appts[i]->status, STATUS_COMPLETED) == 0) completed++;
        else if (strcmp(appts[i]->status, STATUS_CANCELLED) == 0) cancelled++;
        else if (strcmp(appts[i]->status, STATUS_NO_SHOW) == 0) no_show++;
        else if (strcmp(appts[i]->status, STATUS_SCHEDULED) == 0 &&
                 compare_dates(appts[i]->date, today) >= 0) upcoming++;
    }
    
    printf("\nAPPOINTMENT HISTORY:\n");
    printf("  Total Appointments: %d\n", appt_count);
    printf("  Completed: %d\n", completed);
    printf("  Cancelled: %d\n", cancelled);
    printf("  No-Shows: %d\n", no_show);
    printf("  Upcoming: %d\n", upcoming);
    
    // Visit stats
    VisitRecord* visits[100];
    int visit_count = get_patient_history(patient_id, visits, 100);
    
    printf("\nMEDICAL VISITS: %d\n", visit_count);
    
    // Recent visits
    if (visit_count > 0) {
        printf("\nRECENT VISITS (last 3):\n");
        int show_count = visit_count < 3 ? visit_count : 3;
        for (int i = 0; i < show_count; i++) {
            Doctor* doc = search_doctor_by_id(visits[i]->doctor_id);
            printf("  %s - Dr. %s: %s\n",
                   visits[i]->visit_date,
                   doc ? doc->last_name : "?",
                   visits[i]->diagnosis);
        }
    }
    
    // Pending follow-ups
    int pending_followups = 0;
    for (int i = 0; i < visit_count; i++) {
        if (visits[i]->follow_up_needed && 
            !is_empty_string(visits[i]->follow_up_date)) {
            pending_followups++;
        }
    }
    
    if (pending_followups > 0) {
        printf("\nPENDING FOLLOW-UPS: %d\n", pending_followups);
    }
}

/* ==================== Doctor Reports ==================== */

void generate_doctor_workload(int doctor_id, const char* start_date, const char* end_date) {
    Doctor* doctor = search_doctor_by_id(doctor_id);
    if (doctor == NULL) {
        print_error("Doctor not found.");
        return;
    }
    
    print_header("DOCTOR WORKLOAD REPORT");
    printf("Doctor: Dr. %s %s (ID: %d)\n", doctor->first_name, doctor->last_name, doctor_id);
    printf("Specialty: %s | Room: %s\n", doctor->specialty, doctor->room_number);
    printf("Period: %s to %s\n", start_date, end_date);
    print_separator();
    
    // Get all appointments
    Appointment* appts[500];
    int total_count = get_appointments_by_doctor(doctor_id, appts, 500);
    
    int in_range = 0, completed = 0, cancelled = 0, no_show = 0;
    
    for (int i = 0; i < total_count; i++) {
        if (compare_dates(appts[i]->date, start_date) >= 0 &&
            compare_dates(appts[i]->date, end_date) <= 0) {
            in_range++;
            if (strcmp(appts[i]->status, STATUS_COMPLETED) == 0) completed++;
            else if (strcmp(appts[i]->status, STATUS_CANCELLED) == 0) cancelled++;
            else if (strcmp(appts[i]->status, STATUS_NO_SHOW) == 0) no_show++;
        }
    }
    
    printf("\nAPPOINTMENT STATISTICS:\n");
    printf("  Total in Period: %d\n", in_range);
    printf("  Completed: %d (%.1f%%)\n", completed, 
           in_range > 0 ? (completed * 100.0 / in_range) : 0);
    printf("  Cancelled: %d (%.1f%%)\n", cancelled,
           in_range > 0 ? (cancelled * 100.0 / in_range) : 0);
    printf("  No-Shows: %d (%.1f%%)\n", no_show,
           in_range > 0 ? (no_show * 100.0 / in_range) : 0);
    
    // Visit records
    VisitRecord* visits[500];
    int visit_count = get_visits_by_doctor(doctor_id, visits, 500);
    
    int visits_in_range = 0;
    for (int i = 0; i < visit_count; i++) {
        if (compare_dates(visits[i]->visit_date, start_date) >= 0 &&
            compare_dates(visits[i]->visit_date, end_date) <= 0) {
            visits_in_range++;
        }
    }
    
    printf("\nPATIENT VISITS: %d\n", visits_in_range);
}

void generate_doctors_summary(void) {
    print_header("DOCTORS SUMMARY");
    
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    printf("%-5s | %-25s | %-15s | %-8s | %-10s | %s\n",
           "ID", "Name", "Specialty", "Status", "Appts Today", "Occupancy");
    print_separator();
    
    Doctor* current = doctor_list_head;
    int total_doctors = 0, available = 0;
    
    while (current != NULL) {
        total_doctors++;
        if (current->is_available) available++;
        
        Appointment* appts[MAX_TIME_SLOTS];
        int today_count = get_appointments_by_doctor_date(current->doctor_id, today, 
                                                          appts, MAX_TIME_SLOTS);
        int booked = count_booked_slots(current->doctor_id, today);
        
        char name[30];
        snprintf(name, sizeof(name), "Dr. %s %s", current->first_name, current->last_name);
        
        printf("%-5d | %-25s | %-15s | %-8s | %-10d | %d%%\n",
               current->doctor_id,
               name,
               current->specialty,
               current->is_available ? "Active" : "Leave",
               today_count,
               (booked * 100) / MAX_TIME_SLOTS);
        
        current = current->next;
    }
    
    print_separator();
    printf("Total Doctors: %d | Available: %d | On Leave: %d\n",
           total_doctors, available, total_doctors - available);
}

/* ==================== Statistics Reports ==================== */

void display_system_statistics(void) {
    print_header("SYSTEM STATISTICS");
    
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    // Count entities
    int patient_count = get_patient_count();
    int doctor_count = get_doctor_count();
    int appt_count = get_appointment_count();
    int visit_count = get_visit_count();
    
    printf("ENTITY COUNTS:\n");
    printf("  Registered Patients: %d\n", patient_count);
    printf("  Doctors: %d\n", doctor_count);
    printf("  Total Appointments: %d\n", appt_count);
    printf("  Medical Visit Records: %d\n", visit_count);
    
    print_separator();
    
    display_appointment_statistics();
    
    printf("\n");
    display_doctor_statistics();
}

void display_appointment_statistics(void) {
    int total, scheduled, completed, cancelled, no_show;
    get_appointment_stats(&total, &scheduled, &completed, &cancelled, &no_show);
    
    printf("\nAPPOINTMENT STATISTICS:\n");
    printf("  Total: %d\n", total);
    printf("  Scheduled: %d (%.1f%%)\n", scheduled,
           total > 0 ? (scheduled * 100.0 / total) : 0);
    printf("  Completed: %d (%.1f%%)\n", completed,
           total > 0 ? (completed * 100.0 / total) : 0);
    printf("  Cancelled: %d (%.1f%%)\n", cancelled,
           total > 0 ? (cancelled * 100.0 / total) : 0);
    printf("  No-Shows: %d (%.1f%%)\n", no_show,
           total > 0 ? (no_show * 100.0 / total) : 0);
    
    if (total > 0) {
        double completion_rate = (completed * 100.0) / (completed + cancelled + no_show);
        printf("  Completion Rate: %.1f%%\n", completion_rate);
    }
}

void display_patient_statistics(void) {
    printf("\nPATIENT STATISTICS:\n");
    
    int total = get_patient_count();
    int male = 0, female = 0, other = 0;
    
    Patient* current = patient_list_head;
    while (current != NULL) {
        switch (current->gender) {
            case GENDER_MALE: male++; break;
            case GENDER_FEMALE: female++; break;
            default: other++; break;
        }
        current = current->next;
    }
    
    printf("  Total Patients: %d\n", total);
    printf("  Male: %d (%.1f%%)\n", male, total > 0 ? (male * 100.0 / total) : 0);
    printf("  Female: %d (%.1f%%)\n", female, total > 0 ? (female * 100.0 / total) : 0);
    printf("  Other: %d (%.1f%%)\n", other, total > 0 ? (other * 100.0 / total) : 0);
}

void display_doctor_statistics(void) {
    printf("DOCTOR STATISTICS:\n");
    
    int total = 0, available = 0;
    char specialties[20][MAX_SPECIALTY_LEN];
    int specialty_count = get_specialties_list(specialties, 20);
    
    Doctor* current = doctor_list_head;
    while (current != NULL) {
        total++;
        if (current->is_available) available++;
        current = current->next;
    }
    
    printf("  Total Doctors: %d\n", total);
    printf("  Available: %d\n", available);
    printf("  On Leave: %d\n", total - available);
    printf("  Specialties: %d\n", specialty_count);
    
    printf("\n  Specialties List:\n");
    for (int i = 0; i < specialty_count; i++) {
        printf("    - %s\n", specialties[i]);
    }
}

/* ==================== Specialized Reports ==================== */

void generate_upcoming_appointments(int days) {
    print_header("UPCOMING APPOINTMENTS");
    
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    printf("Next %d days from %s:\n", days, today);
    print_separator();
    
    int total_upcoming = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL) {
        if (strcmp(current->status, STATUS_SCHEDULED) == 0 &&
            compare_dates(current->date, today) >= 0) {
            
            Patient* p = search_patient_by_id(current->patient_id);
            Doctor* d = search_doctor_by_id(current->doctor_id);
            char start[MAX_TIME_LEN], end[MAX_TIME_LEN];
            get_slot_times(current->time_slot, start, end);
            
            printf("%s %s | Dr. %-10s | %s %s | %s\n",
                   current->date,
                   start,
                   d ? d->last_name : "?",
                   p ? p->first_name : "?",
                   p ? p->last_name : "",
                   current->reason);
            total_upcoming++;
        }
        current = current->next;
    }
    
    print_separator();
    printf("Total upcoming: %d\n", total_upcoming);
}

void generate_followup_report(void) {
    print_header("PENDING FOLLOW-UPS REPORT");
    
    VisitRecord* results[200];
    int count = get_pending_followups(results, 200);
    
    char today[MAX_DATE_LEN];
    get_current_date(today);
    
    int overdue = 0;
    
    printf("%-10s | %-20s | %-20s | %-10s\n",
           "Due Date", "Patient", "Doctor", "Status");
    print_separator();
    
    for (int i = 0; i < count; i++) {
        Patient* p = search_patient_by_id(results[i]->patient_id);
        Doctor* d = search_doctor_by_id(results[i]->doctor_id);
        
        int is_overdue = compare_dates(results[i]->follow_up_date, today) < 0;
        if (is_overdue) overdue++;
        
        printf("%-10s | %-10s %-9s | Dr. %-15s | %s\n",
               results[i]->follow_up_date,
               p ? p->first_name : "?",
               p ? p->last_name : "",
               d ? d->last_name : "?",
               is_overdue ? "OVERDUE" : "Due");
    }
    
    print_separator();
    printf("Total pending: %d | Overdue: %d\n", count, overdue);
}

void generate_noshow_report(const char* start_date, const char* end_date) {
    print_header("NO-SHOW REPORT");
    printf("Period: %s to %s\n", start_date, end_date);
    print_separator();
    
    int count = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL) {
        if (strcmp(current->status, STATUS_NO_SHOW) == 0 &&
            compare_dates(current->date, start_date) >= 0 &&
            compare_dates(current->date, end_date) <= 0) {
            
            Patient* p = search_patient_by_id(current->patient_id);
            Doctor* d = search_doctor_by_id(current->doctor_id);
            
            printf("%s | %s %s | Dr. %s | %s\n",
                   current->date,
                   p ? p->first_name : "?",
                   p ? p->last_name : "",
                   d ? d->last_name : "?",
                   current->reason);
            count++;
        }
        current = current->next;
    }
    
    print_separator();
    printf("Total no-shows: %d\n", count);
}

void generate_cancellation_report(const char* start_date, const char* end_date) {
    print_header("CANCELLATION REPORT");
    printf("Period: %s to %s\n", start_date, end_date);
    print_separator();
    
    int count = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL) {
        if (strcmp(current->status, STATUS_CANCELLED) == 0 &&
            compare_dates(current->date, start_date) >= 0 &&
            compare_dates(current->date, end_date) <= 0) {
            
            Patient* p = search_patient_by_id(current->patient_id);
            Doctor* d = search_doctor_by_id(current->doctor_id);
            
            printf("%s | %s %s | Dr. %s | %s\n",
                   current->date,
                   p ? p->first_name : "?",
                   p ? p->last_name : "",
                   d ? d->last_name : "?",
                   current->reason);
            count++;
        }
        current = current->next;
    }
    
    print_separator();
    printf("Total cancellations: %d\n", count);
}

/* ==================== Report Menu ==================== */

void reports_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("REPORTS & STATISTICS");
        
        printf("1. Today's Report\n");
        printf("2. Daily Report (Specific Date)\n");
        printf("3. System Statistics\n");
        printf("4. Patient Summary\n");
        printf("5. Export Patient History\n");
        printf("6. Doctors Summary\n");
        printf("7. Upcoming Appointments\n");
        printf("8. Pending Follow-ups\n");
        printf("9. No-Show Report\n");
        printf("0. Back to Main Menu\n\n");
        
        int choice = read_int("Enter choice: ", 0, 9);
        
        switch (choice) {
            case 1:
                generate_today_report();
                press_enter_to_continue();
                break;
                
            case 2: {
                char date[MAX_DATE_LEN];
                printf("Enter Date (YYYY-MM-DD): ");
                read_line(date, MAX_DATE_LEN);
                trim_string(date);
                
                if (validate_date(date)) {
                    generate_daily_report(date);
                } else {
                    print_error("Invalid date format.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 3:
                display_system_statistics();
                press_enter_to_continue();
                break;
                
            case 4: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                generate_patient_summary(patient_id);
                press_enter_to_continue();
                break;
            }
            
            case 5: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                export_patient_history_report(patient_id);
                press_enter_to_continue();
                break;
            }
            
            case 6:
                generate_doctors_summary();
                press_enter_to_continue();
                break;
                
            case 7: {
                int days = read_int("Enter number of days to look ahead: ", 1, 30);
                generate_upcoming_appointments(days);
                press_enter_to_continue();
                break;
            }
            
            case 8:
                generate_followup_report();
                press_enter_to_continue();
                break;
                
            case 9: {
                char start[MAX_DATE_LEN], end[MAX_DATE_LEN];
                printf("Enter Start Date (YYYY-MM-DD): ");
                read_line(start, MAX_DATE_LEN);
                trim_string(start);
                
                printf("Enter End Date (YYYY-MM-DD): ");
                read_line(end, MAX_DATE_LEN);
                trim_string(end);
                
                if (validate_date(start) && validate_date(end)) {
                    generate_noshow_report(start, end);
                } else {
                    print_error("Invalid date format.");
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
