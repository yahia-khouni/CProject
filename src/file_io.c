/**
 * @file file_io.c
 * @brief File I/O function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "file_io.h"
#include "globals.h"
#include "utils.h"

#ifdef _WIN32
#include <direct.h>
#define mkdir(path, mode) _mkdir(path)
#endif

/* ==================== Utility File Operations ==================== */

int file_exists(const char* filepath) {
    FILE* file = fopen(filepath, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

int ensure_file_exists(const char* filepath) {
    if (!file_exists(filepath)) {
        FILE* file = fopen(filepath, "w");
        if (file == NULL) {
            return ERR_FILE_WRITE;
        }
        fclose(file);
    }
    return SUCCESS;
}

int ensure_directory_exists(const char* dirpath) {
    struct stat st = {0};
    if (stat(dirpath, &st) == -1) {
        if (mkdir(dirpath, 0755) != 0) {
            return ERR_FILE_WRITE;
        }
    }
    return SUCCESS;
}

int init_data_files(void) {
    // Create directories
    ensure_directory_exists("data");
    ensure_directory_exists("data/hospital_data");
    ensure_directory_exists("data/hospital_data/schedules");
    ensure_directory_exists("data/hospital_data/reports");
    
    // Create files with headers if they don't exist
    if (!file_exists(PATIENTS_FILE)) {
        FILE* f = fopen(PATIENTS_FILE, "w");
        if (f) {
            fprintf(f, "#PATIENT_ID|NATIONAL_ID|FIRST_NAME|LAST_NAME|DOB|GENDER|PHONE|ADDRESS|BLOOD_TYPE|EMERGENCY_CONTACT|REG_DATE\n");
            fclose(f);
        }
    }
    
    if (!file_exists(DOCTORS_FILE)) {
        FILE* f = fopen(DOCTORS_FILE, "w");
        if (f) {
            fprintf(f, "#DOCTOR_ID|FIRST_NAME|LAST_NAME|SPECIALTY|PHONE|EMAIL|ROOM|IS_AVAILABLE\n");
            fclose(f);
        }
    }
    
    if (!file_exists(APPOINTMENTS_FILE)) {
        FILE* f = fopen(APPOINTMENTS_FILE, "w");
        if (f) {
            fprintf(f, "#APPT_ID|PATIENT_ID|DOCTOR_ID|DATE|TIME_SLOT|STATUS|REASON|CREATED_AT\n");
            fclose(f);
        }
    }
    
    if (!file_exists(VISITS_FILE)) {
        FILE* f = fopen(VISITS_FILE, "w");
        if (f) {
            fprintf(f, "#VISIT_ID|APPT_ID|PATIENT_ID|DOCTOR_ID|DATE|SYMPTOMS|DIAGNOSIS|PRESCRIPTION|NOTES|FOLLOWUP|FOLLOWUP_DATE\n");
            fclose(f);
        }
    }
    
    return SUCCESS;
}

/* ==================== Patient File Operations ==================== */

int load_patients(void) {
    FILE* file = fopen(PATIENTS_FILE, "r");
    if (file == NULL) {
        return ERR_FILE_NOT_FOUND;
    }
    
    char line[MAX_LINE_LEN];
    int count = 0;
    Patient* tail = NULL;
    
    while (fgets(line, sizeof(line), file)) {
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\n') continue;
        
        Patient* patient = (Patient*)malloc(sizeof(Patient));
        if (patient == NULL) {
            fclose(file);
            return ERR_MEMORY_ALLOC;
        }
        
        // Parse line: ID|NATIONAL_ID|FIRST|LAST|DOB|GENDER|PHONE|ADDRESS|BLOOD|EMERGENCY|REG_DATE
        char gender_str[2];
        int fields = sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]",
            &patient->patient_id,
            patient->national_id,
            patient->first_name,
            patient->last_name,
            patient->date_of_birth,
            gender_str,
            patient->phone,
            patient->address,
            patient->blood_type,
            patient->emergency_contact,
            patient->registration_date);
        
        if (fields < 11) {
            free(patient);
            continue;
        }
        
        patient->gender = gender_str[0];
        patient->next = NULL;
        
        // Add to linked list
        if (patient_list_head == NULL) {
            patient_list_head = patient;
        } else {
            tail->next = patient;
        }
        tail = patient;
        count++;
    }
    
    fclose(file);
    return count;
}

int save_patients(void) {
    FILE* file = fopen(PATIENTS_FILE, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "#PATIENT_ID|NATIONAL_ID|FIRST_NAME|LAST_NAME|DOB|GENDER|PHONE|ADDRESS|BLOOD_TYPE|EMERGENCY_CONTACT|REG_DATE\n");
    
    Patient* current = patient_list_head;
    while (current != NULL) {
        fprintf(file, "%d|%s|%s|%s|%s|%c|%s|%s|%s|%s|%s\n",
            current->patient_id,
            current->national_id,
            current->first_name,
            current->last_name,
            current->date_of_birth,
            current->gender,
            current->phone,
            current->address,
            current->blood_type,
            current->emergency_contact,
            current->registration_date);
        current = current->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int append_patient(const Patient* patient) {
    FILE* file = fopen(PATIENTS_FILE, "a");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "%d|%s|%s|%s|%s|%c|%s|%s|%s|%s|%s\n",
        patient->patient_id,
        patient->national_id,
        patient->first_name,
        patient->last_name,
        patient->date_of_birth,
        patient->gender,
        patient->phone,
        patient->address,
        patient->blood_type,
        patient->emergency_contact,
        patient->registration_date);
    
    fclose(file);
    return SUCCESS;
}

/* ==================== Doctor File Operations ==================== */

int load_doctors(void) {
    FILE* file = fopen(DOCTORS_FILE, "r");
    if (file == NULL) {
        return ERR_FILE_NOT_FOUND;
    }
    
    char line[MAX_LINE_LEN];
    int count = 0;
    Doctor* tail = NULL;
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        Doctor* doctor = (Doctor*)malloc(sizeof(Doctor));
        if (doctor == NULL) {
            fclose(file);
            return ERR_MEMORY_ALLOC;
        }
        
        // Parse: ID|FIRST|LAST|SPECIALTY|PHONE|EMAIL|ROOM|IS_AVAILABLE
        int fields = sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%d",
            &doctor->doctor_id,
            doctor->first_name,
            doctor->last_name,
            doctor->specialty,
            doctor->phone,
            doctor->email,
            doctor->room_number,
            &doctor->is_available);
        
        if (fields < 8) {
            free(doctor);
            continue;
        }
        
        doctor->next = NULL;
        
        if (doctor_list_head == NULL) {
            doctor_list_head = doctor;
        } else {
            tail->next = doctor;
        }
        tail = doctor;
        count++;
    }
    
    fclose(file);
    return count;
}

int save_doctors(void) {
    FILE* file = fopen(DOCTORS_FILE, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "#DOCTOR_ID|FIRST_NAME|LAST_NAME|SPECIALTY|PHONE|EMAIL|ROOM|IS_AVAILABLE\n");
    
    Doctor* current = doctor_list_head;
    while (current != NULL) {
        fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%d\n",
            current->doctor_id,
            current->first_name,
            current->last_name,
            current->specialty,
            current->phone,
            current->email,
            current->room_number,
            current->is_available);
        current = current->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int append_doctor(const Doctor* doctor) {
    FILE* file = fopen(DOCTORS_FILE, "a");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%d\n",
        doctor->doctor_id,
        doctor->first_name,
        doctor->last_name,
        doctor->specialty,
        doctor->phone,
        doctor->email,
        doctor->room_number,
        doctor->is_available);
    
    fclose(file);
    return SUCCESS;
}

/* ==================== Appointment File Operations ==================== */

int load_appointments(void) {
    FILE* file = fopen(APPOINTMENTS_FILE, "r");
    if (file == NULL) {
        return ERR_FILE_NOT_FOUND;
    }
    
    char line[MAX_LINE_LEN];
    int count = 0;
    Appointment* tail = NULL;
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        Appointment* appt = (Appointment*)malloc(sizeof(Appointment));
        if (appt == NULL) {
            fclose(file);
            return ERR_MEMORY_ALLOC;
        }
        
        // Parse: ID|PATIENT_ID|DOCTOR_ID|DATE|TIME_SLOT|STATUS|REASON|CREATED_AT
        int fields = sscanf(line, "%d|%d|%d|%[^|]|%d|%[^|]|%[^|]|%[^\n]",
            &appt->appointment_id,
            &appt->patient_id,
            &appt->doctor_id,
            appt->date,
            &appt->time_slot,
            appt->status,
            appt->reason,
            appt->created_at);
        
        if (fields < 8) {
            free(appt);
            continue;
        }
        
        appt->next = NULL;
        
        if (appointment_list_head == NULL) {
            appointment_list_head = appt;
        } else {
            tail->next = appt;
        }
        tail = appt;
        count++;
    }
    
    fclose(file);
    return count;
}

int save_appointments(void) {
    FILE* file = fopen(APPOINTMENTS_FILE, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "#APPT_ID|PATIENT_ID|DOCTOR_ID|DATE|TIME_SLOT|STATUS|REASON|CREATED_AT\n");
    
    Appointment* current = appointment_list_head;
    while (current != NULL) {
        fprintf(file, "%d|%d|%d|%s|%d|%s|%s|%s\n",
            current->appointment_id,
            current->patient_id,
            current->doctor_id,
            current->date,
            current->time_slot,
            current->status,
            current->reason,
            current->created_at);
        current = current->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int append_appointment(const Appointment* appt) {
    FILE* file = fopen(APPOINTMENTS_FILE, "a");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "%d|%d|%d|%s|%d|%s|%s|%s\n",
        appt->appointment_id,
        appt->patient_id,
        appt->doctor_id,
        appt->date,
        appt->time_slot,
        appt->status,
        appt->reason,
        appt->created_at);
    
    fclose(file);
    return SUCCESS;
}

/* ==================== Visit Record File Operations ==================== */

int load_visits(void) {
    FILE* file = fopen(VISITS_FILE, "r");
    if (file == NULL) {
        return ERR_FILE_NOT_FOUND;
    }
    
    char line[MAX_LINE_LEN];
    int count = 0;
    VisitRecord* tail = NULL;
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        VisitRecord* visit = (VisitRecord*)malloc(sizeof(VisitRecord));
        if (visit == NULL) {
            fclose(file);
            return ERR_MEMORY_ALLOC;
        }
        
        // Parse: ID|APPT_ID|PATIENT_ID|DOCTOR_ID|DATE|SYMPTOMS|DIAGNOSIS|PRESCRIPTION|NOTES|FOLLOWUP|FOLLOWUP_DATE
        int fields = sscanf(line, "%d|%d|%d|%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%d|%[^\n]",
            &visit->visit_id,
            &visit->appointment_id,
            &visit->patient_id,
            &visit->doctor_id,
            visit->visit_date,
            visit->symptoms,
            visit->diagnosis,
            visit->prescription,
            visit->notes,
            &visit->follow_up_needed,
            visit->follow_up_date);
        
        if (fields < 10) {
            free(visit);
            continue;
        }
        
        if (fields < 11) {
            visit->follow_up_date[0] = '\0';
        }
        
        visit->next = NULL;
        
        if (visit_list_head == NULL) {
            visit_list_head = visit;
        } else {
            tail->next = visit;
        }
        tail = visit;
        count++;
    }
    
    fclose(file);
    return count;
}

int save_visits(void) {
    FILE* file = fopen(VISITS_FILE, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "#VISIT_ID|APPT_ID|PATIENT_ID|DOCTOR_ID|DATE|SYMPTOMS|DIAGNOSIS|PRESCRIPTION|NOTES|FOLLOWUP|FOLLOWUP_DATE\n");
    
    VisitRecord* current = visit_list_head;
    while (current != NULL) {
        fprintf(file, "%d|%d|%d|%d|%s|%s|%s|%s|%s|%d|%s\n",
            current->visit_id,
            current->appointment_id,
            current->patient_id,
            current->doctor_id,
            current->visit_date,
            current->symptoms,
            current->diagnosis,
            current->prescription,
            current->notes,
            current->follow_up_needed,
            current->follow_up_date);
        current = current->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int append_visit(const VisitRecord* visit) {
    FILE* file = fopen(VISITS_FILE, "a");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "%d|%d|%d|%d|%s|%s|%s|%s|%s|%d|%s\n",
        visit->visit_id,
        visit->appointment_id,
        visit->patient_id,
        visit->doctor_id,
        visit->visit_date,
        visit->symptoms,
        visit->diagnosis,
        visit->prescription,
        visit->notes,
        visit->follow_up_needed,
        visit->follow_up_date);
    
    fclose(file);
    return SUCCESS;
}

/* ==================== Schedule File Operations ==================== */

int load_schedule(int doctor_id, const char* date, DoctorSchedule* schedule) {
    char filepath[MAX_PATH_LEN];
    sprintf(filepath, "%sschedule_%d_%s.txt", SCHEDULES_DIR, doctor_id, date);
    
    schedule->doctor_id = doctor_id;
    safe_strcpy(schedule->date, date, MAX_DATE_LEN);
    
    // Initialize all slots as free
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        schedule->slots[i].slot_index = i;
        get_slot_times(i, schedule->slots[i].start_time, schedule->slots[i].end_time);
        schedule->slots[i].is_booked = 0;
        schedule->slots[i].patient_id = 0;
        schedule->slots[i].appointment_id = 0;
    }
    
    FILE* file = fopen(filepath, "r");
    if (file == NULL) {
        return SUCCESS; // No schedule file means all slots are free
    }
    
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '#' || line[0] == '\n') continue;
        
        int slot_idx, is_booked, patient_id, appt_id;
        if (sscanf(line, "%d|%d|%d|%d", &slot_idx, &is_booked, &patient_id, &appt_id) == 4) {
            if (slot_idx >= 0 && slot_idx < MAX_TIME_SLOTS) {
                schedule->slots[slot_idx].is_booked = is_booked;
                schedule->slots[slot_idx].patient_id = patient_id;
                schedule->slots[slot_idx].appointment_id = appt_id;
            }
        }
    }
    
    fclose(file);
    return SUCCESS;
}

int save_schedule(const DoctorSchedule* schedule) {
    char filepath[MAX_PATH_LEN];
    sprintf(filepath, "%sschedule_%d_%s.txt", SCHEDULES_DIR, schedule->doctor_id, schedule->date);
    
    FILE* file = fopen(filepath, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "#SLOT_INDEX|IS_BOOKED|PATIENT_ID|APPOINTMENT_ID\n");
    
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        fprintf(file, "%d|%d|%d|%d\n",
            schedule->slots[i].slot_index,
            schedule->slots[i].is_booked,
            schedule->slots[i].patient_id,
            schedule->slots[i].appointment_id);
    }
    
    fclose(file);
    return SUCCESS;
}

/* ==================== Report File Operations ==================== */

int write_daily_report(const char* date, const char* content) {
    char filepath[MAX_PATH_LEN];
    sprintf(filepath, "%sdaily_report_%s.txt", REPORTS_DIR, date);
    
    FILE* file = fopen(filepath, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "%s", content);
    fclose(file);
    return SUCCESS;
}

int export_patient_history(int patient_id, const char* content) {
    char filepath[MAX_PATH_LEN];
    sprintf(filepath, "%spatient_history_%d.txt", REPORTS_DIR, patient_id);
    
    FILE* file = fopen(filepath, "w");
    if (file == NULL) {
        return ERR_FILE_WRITE;
    }
    
    fprintf(file, "%s", content);
    fclose(file);
    return SUCCESS;
}

/* ==================== Load/Save All Data ==================== */

int load_all_data(void) {
    init_data_files();
    
    int result;
    
    result = load_patients();
    if (result < 0 && result != ERR_FILE_NOT_FOUND) return result;
    
    result = load_doctors();
    if (result < 0 && result != ERR_FILE_NOT_FOUND) return result;
    
    result = load_appointments();
    if (result < 0 && result != ERR_FILE_NOT_FOUND) return result;
    
    result = load_visits();
    if (result < 0 && result != ERR_FILE_NOT_FOUND) return result;
    
    update_id_counters();
    
    return SUCCESS;
}

int save_all_data(void) {
    int result;
    
    result = save_patients();
    if (result != SUCCESS) return result;
    
    result = save_doctors();
    if (result != SUCCESS) return result;
    
    result = save_appointments();
    if (result != SUCCESS) return result;
    
    result = save_visits();
    if (result != SUCCESS) return result;
    
    return SUCCESS;
}

/* ==================== ID Counter Management ==================== */

void update_id_counters(void) {
    // Find max patient ID
    next_patient_id = PATIENT_ID_START;
    Patient* p = patient_list_head;
    while (p != NULL) {
        if (p->patient_id >= next_patient_id) {
            next_patient_id = p->patient_id + 1;
        }
        p = p->next;
    }
    
    // Find max doctor ID
    next_doctor_id = DOCTOR_ID_START;
    Doctor* d = doctor_list_head;
    while (d != NULL) {
        if (d->doctor_id >= next_doctor_id) {
            next_doctor_id = d->doctor_id + 1;
        }
        d = d->next;
    }
    
    // Find max appointment ID
    next_appointment_id = APPOINTMENT_ID_START;
    Appointment* a = appointment_list_head;
    while (a != NULL) {
        if (a->appointment_id >= next_appointment_id) {
            next_appointment_id = a->appointment_id + 1;
        }
        a = a->next;
    }
    
    // Find max visit ID
    next_visit_id = VISIT_ID_START;
    VisitRecord* v = visit_list_head;
    while (v != NULL) {
        if (v->visit_id >= next_visit_id) {
            next_visit_id = v->visit_id + 1;
        }
        v = v->next;
    }
}
