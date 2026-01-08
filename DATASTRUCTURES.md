# 📊 Data Structures Documentation

## Hospital Management System - Technical Documentation

This document provides a comprehensive explanation of the data structures used in the Hospital Management System, including their design rationale, implementation details, and usage patterns.

---

## Table of Contents

1. [Overview](#overview)
2. [Why These Data Structures?](#why-these-data-structures)
3. [Detailed Data Structure Documentation](#detailed-data-structure-documentation)
   - [Patient Structure](#1-patient-structure)
   - [Doctor Structure](#2-doctor-structure)
   - [Appointment Structure](#3-appointment-structure)
   - [VisitRecord Structure](#4-visitrecord-structure)
   - [TimeSlot Structure](#5-timeslot-structure)
   - [DoctorSchedule Structure](#6-doctorschedule-structure)
   - [QueueNode Structure](#7-queuenode-structure)
   - [WaitingQueue Structure](#8-waitingqueue-structure)
   - [Statistics Structure](#9-statistics-structure)
4. [Linked List Implementation](#linked-list-implementation)
5. [Priority Queue Implementation](#priority-queue-implementation)
6. [Memory Management](#memory-management)

---

## Overview

The Hospital Management System uses a combination of data structures to efficiently manage hospital operations:

| Data Structure | Type | Purpose |
|----------------|------|---------|
| Patient List | Singly Linked List | Dynamic patient record storage |
| Doctor List | Singly Linked List | Dynamic doctor record storage |
| Appointment List | Singly Linked List | Dynamic appointment storage |
| Visit Record List | Singly Linked List | Medical history storage |
| Doctor Schedule | 2D Array | Fixed time slot management |
| Waiting Queue | Priority Queue (Linked List) | Patient prioritization |

### Design Philosophy

The system was designed with the following principles:

1. **Dynamic Memory**: Linked lists allow the system to grow without predefined limits
2. **Efficient Operations**: O(1) insertion at head, O(n) search operations
3. **Data Persistence**: All structures serialize to pipe-delimited text files
4. **Modularity**: Each entity has its own structure with clear relationships

---

## Why These Data Structures?

### Linked Lists for Entity Storage

**Why not arrays?**
- Arrays require predefined maximum size
- Insertion/deletion in arrays requires shifting elements (O(n))
- Memory is wasted if array is not fully utilized

**Why linked lists?**
- Dynamic sizing - grows as needed
- O(1) insertion at head
- Each node is independently allocated
- Easy to add/remove records without reorganizing

**Trade-offs accepted:**
- O(n) search time (acceptable for small-medium datasets)
- Extra memory for pointers
- No random access

### Priority Queue for Waiting Room

**Why priority queue?**
- Emergency patients must be seen first
- Scheduled appointments have priority over walk-ins
- FIFO ordering within same priority level

**Implementation choice: Linked list with priority insertion**
- Maintains sorted order on insertion
- O(n) insertion, O(1) removal
- Simple implementation without heap complexity

### Fixed Array for Time Slots

**Why fixed 2D array for schedules?**
- Number of time slots is fixed (16 per day)
- O(1) access to any slot
- Simple mapping from time to index
- Memory footprint is predictable

---

## Detailed Data Structure Documentation

---

### 1. Patient Structure

```c
typedef struct Patient {
    int patient_id;                              // Unique identifier
    char national_id[MAX_NATIONAL_ID_LEN];       // Government ID (20 chars)
    char first_name[MAX_NAME_LEN];               // First name (50 chars)
    char last_name[MAX_NAME_LEN];                // Last name (50 chars)
    char date_of_birth[MAX_DATE_LEN];            // DOB: YYYY-MM-DD (11 chars)
    char gender;                                 // 'M' or 'F'
    char phone[MAX_PHONE_LEN];                   // Phone number (15 chars)
    char address[MAX_ADDRESS_LEN];               // Address (200 chars)
    char blood_type[MAX_BLOOD_TYPE_LEN];         // Blood type (5 chars)
    char emergency_contact[MAX_PHONE_LEN];       // Emergency contact (15 chars)
    char registration_date[MAX_DATE_LEN];        // Registration date (11 chars)
    struct Patient* next;                        // Pointer to next patient
} Patient;
```

#### Purpose
Stores complete patient demographic and contact information for hospital registration.

#### Field Details

| Field | Size | Description | Validation |
|-------|------|-------------|------------|
| `patient_id` | 4 bytes | Auto-incremented unique ID | Starts at 1000 |
| `national_id` | 20 bytes | Government-issued ID | Must be unique |
| `first_name` | 50 bytes | Patient's first name | Required, trimmed |
| `last_name` | 50 bytes | Patient's family name | Required, trimmed |
| `date_of_birth` | 11 bytes | Birth date | Format: YYYY-MM-DD |
| `gender` | 1 byte | Biological sex | 'M' or 'F' only |
| `phone` | 15 bytes | Contact number | Digits and dashes |
| `address` | 200 bytes | Residential address | Optional |
| `blood_type` | 5 bytes | Blood group | A+, A-, B+, B-, AB+, AB-, O+, O- |
| `emergency_contact` | 15 bytes | Emergency phone | Format: Name-Phone |
| `registration_date` | 11 bytes | When registered | Auto-set to current date |
| `next` | 8 bytes | Link to next node | NULL if last |

#### Memory Layout
```
Total size per patient: ~380 bytes + pointer overhead
```

#### Usage Example
```c
// Create new patient
Patient* p = create_patient("NAT001", "John", "Doe", "1990-05-15", 'M',
                            "0551234567", "123 Main St", "O+", "Jane-0559876543");

// Search by ID
Patient* found = search_patient_by_id(1001);

// Traverse all patients
Patient* current = patient_list_head;
while (current != NULL) {
    display_patient(current);
    current = current->next;
}
```

#### Linked List Operations Complexity

| Operation | Time Complexity | Description |
|-----------|-----------------|-------------|
| Insert (head) | O(1) | Add new patient |
| Search by ID | O(n) | Linear scan |
| Search by name | O(n) | Linear scan with strcmp |
| Delete | O(n) | Find + remove |
| Count | O(n) | Traverse entire list |

---

### 2. Doctor Structure

```c
typedef struct Doctor {
    int doctor_id;                               // Unique identifier
    char first_name[MAX_NAME_LEN];               // First name (50 chars)
    char last_name[MAX_NAME_LEN];                // Last name (50 chars)
    char specialty[MAX_SPECIALTY_LEN];           // Medical specialty (50 chars)
    char phone[MAX_PHONE_LEN];                   // Contact number (15 chars)
    char email[MAX_EMAIL_LEN];                   // Email address (100 chars)
    char room_number[MAX_ROOM_LEN];              // Office/examination room (10 chars)
    int is_active;                               // 1 = active, 0 = inactive
    struct Doctor* next;                         // Pointer to next doctor
} Doctor;
```

#### Purpose
Manages physician information including contact details, specialty, and availability status.

#### Field Details

| Field | Size | Description | Validation |
|-------|------|-------------|------------|
| `doctor_id` | 4 bytes | Auto-incremented ID | Starts at 100 |
| `first_name` | 50 bytes | Doctor's first name | Required |
| `last_name` | 50 bytes | Doctor's family name | Required |
| `specialty` | 50 bytes | Medical specialty | e.g., "Cardiology" |
| `phone` | 15 bytes | Contact number | Digits and dashes |
| `email` | 100 bytes | Email address | Contains @ |
| `room_number` | 10 bytes | Examination room | e.g., "R101" |
| `is_active` | 4 bytes | Availability flag | 0 or 1 |
| `next` | 8 bytes | Link to next node | NULL if last |

#### Memory Layout
```
Total size per doctor: ~295 bytes + pointer overhead
```

#### Relationship with Other Structures
```
Doctor (1) ──────< (many) Appointment
Doctor (1) ──────< (many) VisitRecord
Doctor (1) ──────< (many) DoctorSchedule
```

#### Usage Example
```c
// Create doctor
Doctor* d = create_doctor("Ahmed", "Hassan", "General Medicine",
                          "0551001001", "ahmed@hospital.com", "R101");

// Find available doctors
Doctor* available[MAX_DOCTORS];
int count = get_available_doctors(available, MAX_DOCTORS);

// Search by specialty
Doctor* cardiologists[10];
int num = search_doctors_by_specialty("Cardiology", cardiologists, 10);
```

---

### 3. Appointment Structure

```c
typedef struct Appointment {
    int appointment_id;                          // Unique identifier
    int patient_id;                              // Foreign key to Patient
    int doctor_id;                               // Foreign key to Doctor
    char date[MAX_DATE_LEN];                     // Appointment date (11 chars)
    int time_slot;                               // Time slot index (0-15)
    AppointmentStatus status;                    // Enum: scheduled, completed, etc.
    char reason[MAX_REASON_LEN];                 // Visit reason (200 chars)
    char notes[MAX_NOTES_LEN];                   // Additional notes (500 chars)
    char created_date[MAX_DATE_LEN];             // When booked (11 chars)
    struct Appointment* next;                    // Pointer to next appointment
} Appointment;
```

#### Purpose
Tracks scheduled medical appointments with status tracking and conflict prevention.

#### Appointment Status Enum
```c
typedef enum {
    STATUS_SCHEDULED = 0,    // Booked, waiting
    STATUS_COMPLETED = 1,    // Visit finished
    STATUS_CANCELLED = 2,    // Cancelled by patient/staff
    STATUS_NO_SHOW = 3,      // Patient didn't arrive
    STATUS_IN_PROGRESS = 4   // Currently being seen
} AppointmentStatus;
```

#### Time Slot Mapping
```c
// 16 slots, 30 minutes each, starting at 08:00
Slot 0  → 08:00    Slot 8  → 12:00
Slot 1  → 08:30    Slot 9  → 12:30
Slot 2  → 09:00    Slot 10 → 13:00
Slot 3  → 09:30    Slot 11 → 13:30
Slot 4  → 10:00    Slot 12 → 14:00
Slot 5  → 10:30    Slot 13 → 14:30
Slot 6  → 11:00    Slot 14 → 15:00
Slot 7  → 11:30    Slot 15 → 15:30
```

#### Conflict Detection Algorithm
```c
// Pseudo-code for booking validation
int is_slot_available(int doctor_id, char* date, int slot) {
    for each appointment in list:
        if appointment.doctor_id == doctor_id AND
           appointment.date == date AND
           appointment.time_slot == slot AND
           appointment.status == SCHEDULED:
            return FALSE;  // Conflict!
    return TRUE;  // Slot is free
}
```

#### Usage Example
```c
// Book appointment
Appointment* apt = book_appointment(patient_id, doctor_id, "2026-01-15", 
                                    5, "Annual checkup");

// Check availability
if (is_slot_available(doctor_id, date, slot)) {
    // Book it
}

// Get today's appointments
Appointment* today[100];
int count = get_todays_appointments(today, 100);
```

---

### 4. VisitRecord Structure

```c
typedef struct VisitRecord {
    int visit_id;                                // Unique identifier
    int appointment_id;                          // Foreign key to Appointment
    int patient_id;                              // Foreign key to Patient
    int doctor_id;                               // Foreign key to Doctor
    char visit_date[MAX_DATE_LEN];               // Visit date (11 chars)
    char diagnosis[MAX_DIAGNOSIS_LEN];           // Medical diagnosis (500 chars)
    char treatment[MAX_TREATMENT_LEN];           // Treatment plan (500 chars)
    char prescription[MAX_PRESCRIPTION_LEN];     // Medications (500 chars)
    char notes[MAX_NOTES_LEN];                   // Doctor's notes (500 chars)
    char follow_up_date[MAX_DATE_LEN];           // Next visit date (11 chars)
    struct VisitRecord* next;                    // Pointer to next record
} VisitRecord;
```

#### Purpose
Maintains medical history including diagnoses, treatments, and prescriptions for each patient visit.

#### Field Details

| Field | Size | Description |
|-------|------|-------------|
| `visit_id` | 4 bytes | Auto-incremented ID |
| `appointment_id` | 4 bytes | Links to appointment |
| `patient_id` | 4 bytes | Links to patient |
| `doctor_id` | 4 bytes | Links to doctor |
| `visit_date` | 11 bytes | Date of visit |
| `diagnosis` | 500 bytes | Medical findings |
| `treatment` | 500 bytes | Treatment provided |
| `prescription` | 500 bytes | Medications prescribed |
| `notes` | 500 bytes | Additional observations |
| `follow_up_date` | 11 bytes | Next appointment date |

#### Memory Layout
```
Total size per visit record: ~2040 bytes + pointer overhead
```

#### Relationship Diagram
```
Patient ←──── VisitRecord ────→ Appointment
                  │
                  └──────────→ Doctor
```

#### Usage Example
```c
// Create visit from appointment
VisitRecord* visit = create_visit_record(appointment_id);

// Get patient's medical history
VisitRecord* history[50];
int count = get_patient_visits(patient_id, history, 50);

// Display complete history
display_patient_history(patient_id);
```

---

### 5. TimeSlot Structure

```c
typedef struct {
    int slot_index;                              // 0-15 index
    char start_time[MAX_TIME_LEN];               // "HH:MM" format
    char end_time[MAX_TIME_LEN];                 // "HH:MM" format
    int is_booked;                               // 0 = free, 1 = booked
    int patient_id;                              // If booked, which patient
    int appointment_id;                          // If booked, which appointment
} TimeSlot;
```

#### Purpose
Represents a single 30-minute time window in a doctor's daily schedule.

#### Time Calculation
```c
// Convert slot index to time string
void slot_to_time(int slot, char* time_str) {
    int hour = 8 + (slot / 2);      // Start at 08:00
    int minute = (slot % 2) * 30;    // 0 or 30 minutes
    sprintf(time_str, "%02d:%02d", hour, minute);
}

// Convert time string to slot index
int time_to_slot(const char* time_str) {
    int hour, minute;
    sscanf(time_str, "%d:%d", &hour, &minute);
    return (hour - 8) * 2 + (minute / 30);
}
```

#### Visual Representation
```
┌──────┬───────────┬────────┬───────────┬─────────────┐
│ Slot │   Time    │ Booked │ Patient   │ Appointment │
├──────┼───────────┼────────┼───────────┼─────────────┤
│  0   │ 08:00     │   ✓    │ 1001      │ 5001        │
│  1   │ 08:30     │   ✗    │ -         │ -           │
│  2   │ 09:00     │   ✓    │ 1003      │ 5002        │
│ ...  │ ...       │  ...   │ ...       │ ...         │
└──────┴───────────┴────────┴───────────┴─────────────┘
```

---

### 6. DoctorSchedule Structure

```c
typedef struct {
    int doctor_id;                               // Which doctor
    char date[MAX_DATE_LEN];                     // Which day
    TimeSlot slots[MAX_TIME_SLOTS];              // Array of 16 slots
    int total_booked;                            // Count of booked slots
} DoctorSchedule;
```

#### Purpose
Manages a single doctor's complete daily schedule with all time slots.

#### Why Fixed Array?
```
Advantages:
✓ O(1) access to any slot by index
✓ Fixed memory footprint (predictable)
✓ Simple serialization/deserialization
✓ Easy occupancy calculation

Array size: 16 slots × ~40 bytes = ~640 bytes per schedule
```

#### Schedule File Format
```
doctor_id|date|slot0_booked|slot0_patient|slot1_booked|slot1_patient|...
```

#### Usage Example
```c
// Initialize empty schedule
DoctorSchedule schedule;
init_daily_schedule(&schedule, doctor_id, "2026-01-15");

// Book a slot
book_schedule_slot(&schedule, 5, patient_id, appointment_id);

// Check availability
if (!schedule.slots[slot].is_booked) {
    // Available!
}

// Calculate occupancy
float occupancy = (float)schedule.total_booked / MAX_TIME_SLOTS * 100;
```

---

### 7. QueueNode Structure

```c
typedef struct QueueNode {
    int patient_id;                              // Patient in queue
    int doctor_id;                               // Assigned doctor
    int appointment_id;                          // Related appointment (0 for walk-in)
    int priority;                                // 1=emergency, 2=scheduled, 3=walk-in
    char check_in_time[MAX_TIME_LEN];            // When they checked in
    struct QueueNode* next;                      // Next in queue
} QueueNode;
```

#### Purpose
Represents a single patient waiting to be seen, with priority information.

#### Priority Levels
```c
#define PRIORITY_EMERGENCY   1    // Immediate attention needed
#define PRIORITY_APPOINTMENT 2    // Has scheduled appointment
#define PRIORITY_WALKIN      3    // No appointment, lowest priority
```

#### Priority Queue Behavior
```
Queue State:                    After Emergency Arrives:
┌─────────────────────────┐     ┌─────────────────────────┐
│ P2: Scheduled (check 09:00)│   │ P1: Emergency (check 09:15)│ ← NEW
├─────────────────────────┤     ├─────────────────────────┤
│ P3: Walk-in (check 09:05)  │   │ P2: Scheduled (check 09:00)│
├─────────────────────────┤     ├─────────────────────────┤
│ P4: Walk-in (check 09:10)  │   │ P3: Walk-in (check 09:05)  │
└─────────────────────────┘     ├─────────────────────────┤
                                │ P4: Walk-in (check 09:10)  │
                                └─────────────────────────┘
```

---

### 8. WaitingQueue Structure

```c
typedef struct {
    QueueNode* front;                            // First in queue
    QueueNode* rear;                             // Last in queue
    int count;                                   // Total waiting
} WaitingQueue;
```

#### Purpose
Manages the entire waiting room as a priority queue with O(1) access to front/rear.

#### Implementation: Priority Insertion
```c
void enqueue_patient(int patient_id, int doctor_id, int appointment_id, int priority) {
    QueueNode* new_node = create_queue_node(...);
    
    // Empty queue
    if (queue.front == NULL) {
        queue.front = queue.rear = new_node;
        return;
    }
    
    // Higher priority than front (lower number = higher priority)
    if (priority < queue.front->priority) {
        new_node->next = queue.front;
        queue.front = new_node;
        return;
    }
    
    // Find correct position (maintain FIFO within same priority)
    QueueNode* current = queue.front;
    while (current->next != NULL && current->next->priority <= priority) {
        current = current->next;
    }
    
    new_node->next = current->next;
    current->next = new_node;
    
    if (new_node->next == NULL) {
        queue.rear = new_node;
    }
}
```

#### Complexity Analysis

| Operation | Time | Description |
|-----------|------|-------------|
| Enqueue (priority) | O(n) | Find correct position |
| Dequeue | O(1) | Remove from front |
| Peek | O(1) | View front |
| Count | O(1) | Stored in struct |

#### Usage Example
```c
// Initialize queue
init_waiting_queue();

// Check-in patient with appointment
check_in_patient(appointment_id);  // Priority 2

// Emergency walk-in
check_in_emergency(patient_id, doctor_id);  // Priority 1

// Call next patient
int patient_id, doctor_id;
if (dequeue_patient(&patient_id, &doctor_id) == SUCCESS) {
    printf("Now serving patient %d\n", patient_id);
}
```

---

### 9. Statistics Structure

```c
typedef struct {
    int total_patients;                          // Registered patients
    int total_doctors;                           // Active doctors
    int total_appointments;                      // All appointments
    int total_visits;                            // Completed visits
    int appointments_today;                      // Today's count
    int patients_waiting;                        // Current queue size
    int appointments_completed_today;            // Today's completed
} Statistics;
```

#### Purpose
Aggregates system-wide metrics for administrative reporting.

#### Usage
```c
// Global statistics instance
Statistics system_stats;

// Update after operations
system_stats.total_patients = get_patient_count();
system_stats.patients_waiting = get_queue_length();

// Display dashboard
display_system_statistics();
```

---

## Linked List Implementation

### Generic Operations Pattern

All entity linked lists follow this pattern:

```c
// HEAD pointer (global)
EntityType* entity_list_head = NULL;

// CREATE: Insert at head O(1)
EntityType* create_entity(...) {
    EntityType* new_node = malloc(sizeof(EntityType));
    // ... initialize fields ...
    new_node->next = entity_list_head;
    entity_list_head = new_node;
    return new_node;
}

// READ: Linear search O(n)
EntityType* search_by_id(int id) {
    EntityType* current = entity_list_head;
    while (current != NULL) {
        if (current->id == id) return current;
        current = current->next;
    }
    return NULL;
}

// UPDATE: Search + modify O(n)
int update_entity(int id, ...) {
    EntityType* entity = search_by_id(id);
    if (entity == NULL) return ERR_NOT_FOUND;
    // ... update fields ...
    return SUCCESS;
}

// DELETE: Search + unlink O(n)
int delete_entity(int id) {
    if (entity_list_head == NULL) return ERR_NOT_FOUND;
    
    // Special case: deleting head
    if (entity_list_head->id == id) {
        EntityType* temp = entity_list_head;
        entity_list_head = entity_list_head->next;
        free(temp);
        return SUCCESS;
    }
    
    // Search for node before target
    EntityType* current = entity_list_head;
    while (current->next != NULL && current->next->id != id) {
        current = current->next;
    }
    
    if (current->next == NULL) return ERR_NOT_FOUND;
    
    EntityType* temp = current->next;
    current->next = temp->next;
    free(temp);
    return SUCCESS;
}

// COUNT: Traverse all O(n)
int get_entity_count(void) {
    int count = 0;
    EntityType* current = entity_list_head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}
```

### Memory Diagram

```
patient_list_head
        │
        ▼
    ┌────────────┐     ┌────────────┐     ┌────────────┐
    │ Patient 1  │     │ Patient 2  │     │ Patient 3  │
    │ id: 1003   │────→│ id: 1002   │────→│ id: 1001   │────→ NULL
    │ name: Omar │     │ name: Aisha│     │ name: Khalid│
    └────────────┘     └────────────┘     └────────────┘
```

---

## Priority Queue Implementation

### Insertion Algorithm

```
ENQUEUE(patient_id, doctor_id, priority):
    1. Create new node with given data
    2. If queue is empty:
           front = rear = new_node
           return
    3. If new_node.priority < front.priority:
           new_node.next = front
           front = new_node
           return
    4. Find position where:
           current.priority <= priority < current.next.priority
       (or end of queue)
    5. Insert new_node after current
    6. Update rear if necessary
```

### Dequeue Algorithm

```
DEQUEUE():
    1. If queue is empty:
           return ERROR
    2. Store front node data
    3. Move front to front.next
    4. Free old front node
    5. If front is now NULL:
           rear = NULL
    6. Decrement count
    7. Return stored data
```

### Visual Example

```
Initial: Empty queue
         front = NULL, rear = NULL, count = 0

After enqueue(P1, priority=2):
         front ─→ [P1|pri=2] ←─ rear
         count = 1

After enqueue(P2, priority=3):
         front ─→ [P1|pri=2] ─→ [P2|pri=3] ←─ rear
         count = 2

After enqueue(P3, priority=1):  // Emergency!
         front ─→ [P3|pri=1] ─→ [P1|pri=2] ─→ [P2|pri=3] ←─ rear
         count = 3

After dequeue():  // Returns P3 (emergency)
         front ─→ [P1|pri=2] ─→ [P2|pri=3] ←─ rear
         count = 2
```

---

## Memory Management

### Allocation Strategy

```c
// All allocations use malloc with error checking
Patient* new_patient = (Patient*)malloc(sizeof(Patient));
if (new_patient == NULL) {
    return ERR_MEMORY_ALLOC;
}
```

### Deallocation Pattern

```c
// Free entire linked list
void free_patient_list(void) {
    Patient* current = patient_list_head;
    while (current != NULL) {
        Patient* next = current->next;
        free(current);
        current = next;
    }
    patient_list_head = NULL;
}

// Free all system memory on shutdown
void free_all_memory(void) {
    free_patient_list();
    free_doctor_list();
    free_appointment_list();
    free_visit_list();
    free_waiting_queue();
}
```

### Memory Leak Prevention

1. **Always free before reassigning pointers**
2. **Set freed pointers to NULL**
3. **Call free_all_memory() on program exit**
4. **Match every malloc with a free**

---

## Summary Table

| Structure | Type | Size | Primary Operations |
|-----------|------|------|-------------------|
| Patient | Linked List Node | ~380 bytes | CRUD, Search |
| Doctor | Linked List Node | ~295 bytes | CRUD, Search |
| Appointment | Linked List Node | ~740 bytes | Book, Cancel, Update |
| VisitRecord | Linked List Node | ~2040 bytes | Create, View History |
| TimeSlot | Array Element | ~40 bytes | Book, Free |
| DoctorSchedule | Struct with Array | ~700 bytes | Init, Display |
| QueueNode | Priority Queue Node | ~50 bytes | Enqueue, Dequeue |
| WaitingQueue | Queue Container | ~20 bytes | Manage Queue |
| Statistics | Plain Struct | ~28 bytes | Track Metrics |

---

## Conclusion

The data structures in this Hospital Management System were chosen to balance:

- **Simplicity**: Easy to understand and maintain
- **Efficiency**: Appropriate for expected data volumes
- **Flexibility**: Dynamic sizing for unpredictable growth
- **Persistence**: Easy serialization to text files

For a production system with thousands of records, consider:
- Hash tables for O(1) lookups
- B-trees for sorted data
- Database backend for persistence
- Memory pools for allocation

---

*Document generated for Hospital Management System - C Programming Project*
