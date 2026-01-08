# 📊 Data Structures Documentation

## Hospital Management System

This document explains the data structures used in the simplified Hospital Management System.

---

## Overview

The system uses **4 main data structures**, all implemented as **singly linked lists** for dynamic memory management:

| Structure | Purpose | Key Fields |
|-----------|---------|------------|
| Patient | Store patient records | ID, name, phone, medical info |
| Doctor | Store doctor records | ID, name, specialty, room |
| Appointment | Track appointments | Patient ID, Doctor ID, date, slot |
| QueueNode | Waiting room queue | Patient ID, Doctor ID, arrival time |

---

## Why Linked Lists?

### Advantages
- **Dynamic size**: No predefined limit on records
- **Easy insertion**: O(1) at head
- **No wasted memory**: Allocate only what's needed
- **Simple deletion**: Just update pointers

### Trade-offs
- **O(n) search**: Must traverse list to find items
- **Extra memory**: Pointer overhead per node
- **No random access**: Can't jump to index

### When Arrays Would Be Better
- Fixed, known size (like time slots: 16 per day)
- Need random access by index
- Memory is constrained

---

## Data Structure Details

### 1. Patient Structure

```c
typedef struct Patient {
    int patient_id;                    // Unique ID (1001, 1002...)
    char national_id[20];              // Government ID
    char first_name[50];               // First name
    char last_name[50];                // Last name
    char date_of_birth[11];            // YYYY-MM-DD
    char gender;                       // 'M' or 'F'
    char phone[15];                    // Phone number
    char address[100];                 // Home address
    char blood_type[4];                // A+, B-, O+, etc.
    char emergency_contact[50];        // Emergency info
    char registration_date[11];        // When registered
    struct Patient* next;              // → Next patient
} Patient;
```

**Memory**: ~360 bytes per patient

**Operations**:
| Operation | Complexity | Function |
|-----------|------------|----------|
| Create | O(1) | `create_patient()` |
| Search by ID | O(n) | `search_patient_by_id()` |
| Search by name | O(n) | `search_patients_by_name()` |
| Delete | O(n) | `delete_patient()` |
| Count | O(n) | `get_patient_count()` |

---

### 2. Doctor Structure

```c
typedef struct Doctor {
    int doctor_id;                     // Unique ID (101, 102...)
    char first_name[50];               // First name
    char last_name[50];                // Last name
    char specialty[50];                // Cardiology, Pediatrics, etc.
    char phone[15];                    // Phone number
    char email[50];                    // Email address
    char room_number[10];              // Room R101, R102, etc.
    int is_available;                  // 1=yes, 0=no
    struct Doctor* next;               // → Next doctor
} Doctor;
```

**Memory**: ~240 bytes per doctor

**Operations**: Same as Patient (CRUD + Search)

---

### 3. Appointment Structure

```c
typedef struct Appointment {
    int appointment_id;                // Unique ID (5001, 5002...)
    int patient_id;                    // → Patient
    int doctor_id;                     // → Doctor
    char date[11];                     // YYYY-MM-DD
    int time_slot;                     // 0-15 (see time slots)
    char status[15];                   // Scheduled/Completed/Cancelled
    char reason[100];                  // Reason for visit
    struct Appointment* next;          // → Next appointment
} Appointment;
```

**Memory**: ~150 bytes per appointment

**Key Operation - Conflict Detection**:
```c
int is_slot_available(int doctor_id, const char* date, int slot) {
    Appointment* a = appointment_list_head;
    while (a) {
        if (a->doctor_id == doctor_id &&
            strcmp(a->date, date) == 0 &&
            a->time_slot == slot &&
            strcmp(a->status, "Scheduled") == 0) {
            return 0;  // Conflict!
        }
        a = a->next;
    }
    return 1;  // Available
}
```

---

### 4. QueueNode Structure (Simple FIFO)

```c
typedef struct QueueNode {
    int patient_id;                    // Patient waiting
    int doctor_id;                     // Which doctor
    char arrival_time[6];              // HH:MM
    struct QueueNode* next;            // → Next in queue
} QueueNode;
```

**Memory**: ~20 bytes per node

**Queue Operation**:
```
ENQUEUE: Add to rear → O(1)
DEQUEUE: Remove from front → O(1)

Queue: [Front] → Patient1 → Patient2 → Patient3 → [Rear]
                    ↑                                ↑
                 Dequeue                          Enqueue
```

---

## Linked List Visualization

```
patient_list_head
       │
       ▼
   ┌────────┐     ┌────────┐     ┌────────┐
   │ P:1003 │────→│ P:1002 │────→│ P:1001 │────→ NULL
   │ Khalid │     │ Aisha  │     │ Omar   │
   └────────┘     └────────┘     └────────┘

   (newest)                      (oldest)
```

**Note**: New items are inserted at HEAD for O(1) insertion.

---

## Global Variables

```c
// List heads (start of each linked list)
Patient* patient_list_head = NULL;
Doctor* doctor_list_head = NULL;
Appointment* appointment_list_head = NULL;

// Queue pointers
QueueNode* queue_front = NULL;
QueueNode* queue_rear = NULL;
int queue_count = 0;

// ID counters (auto-increment)
int next_patient_id = 1001;
int next_doctor_id = 101;
int next_appointment_id = 5001;
```

---

## File Persistence

Data is saved to pipe-delimited text files:

**patients.txt**:
```
1001|NAT001|Khalid|Mohammed|1985-03-15|M|0555100001|123 Main St|A+|Wife-0555200001|2026-01-08
```

**doctors.txt**:
```
101|Ahmed|Hassan|General Medicine|0551001001|ahmed@hospital.com|R101|1
```

**appointments.txt**:
```
5001|1001|101|2026-01-10|4|Scheduled|Checkup
```

---

## Memory Management

**Allocation**: Each `create_*` function uses `malloc()`

**Deallocation**: `free_all_memory()` traverses all lists and frees nodes:

```c
void free_all_memory(void) {
    // Free patients
    Patient* p = patient_list_head;
    while (p) {
        Patient* next = p->next;
        free(p);
        p = next;
    }
    patient_list_head = NULL;
    
    // Same for doctors, appointments, queue...
}
```

---

## Summary

| Aspect | Implementation |
|--------|----------------|
| Storage | Singly linked lists |
| Insertion | O(1) at head |
| Search | O(n) linear |
| Deletion | O(n) find + O(1) remove |
| Persistence | Pipe-delimited text files |
| Queue | Simple FIFO (front/rear pointers) |

This design prioritizes **simplicity** and **ease of understanding** over raw performance, making it ideal for educational purposes.
