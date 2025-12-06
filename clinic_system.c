// CLINIC APPOINTMENT SYSTEM - Complete Implementation
// Features: File handling, time slot management, double booking prevention, CRUD operations

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DOCTORS 100
#define MAX_PATIENTS 100
#define MAX_APPOINTMENTS 500
#define MAX_SLOTS 20
#define DOCTOR_FILE "doctors.txt"
#define PATIENT_FILE "patients.txt"
#define APPOINTMENT_FILE "appointments.txt"

// ---------------------- STRUCTURE DEFINITIONS ----------------------

typedef struct {
    int slotId;
    char time[20];      // e.g., "09:00-10:00"
    int isAvailable;    // 1 = available, 0 = booked
} TimeSlot;

typedef struct {
    int id;
    char name[50];
    char specialty[50];
    char phone[15];
    int slotCount;
    TimeSlot slots[MAX_SLOTS];
} Doctor;

typedef struct {
    int id;
    char name[50];
    int age;
    char gender[10];
    char phone[15];
    char address[100];
} Patient;

typedef struct {
    int id;
    int doctorId;
    int patientId;
    int slotId;
    char date[15];          // DD-MM-YYYY
    char time[20];          // HH:MM-HH:MM
    char status[20];        // Scheduled, Cancelled, Completed
} Appointment;

// ---------------------- GLOBAL ARRAYS ----------------------

Doctor doctors[MAX_DOCTORS];
Patient patients[MAX_PATIENTS];
Appointment appointments[MAX_APPOINTMENTS];

int doctorCount = 0;
int patientCount = 0;
int appointmentCount = 0;

// ---------------------- FUNCTION DECLARATIONS ----------------------

// File handling
void loadData();
void saveData();
void loadDoctors();
void loadPatients();
void loadAppointments();
void saveDoctors();
void savePatients();
void saveAppointments();

// Doctor management
void addDoctor();
void viewDoctors();
void setDoctorAvailability();
Doctor* findDoctorById(int id);

// Patient management
void registerPatient();
void viewPatients();
Patient* findPatientById(int id);

// Appointment management
void bookAppointment();
void viewAppointments();
void viewMyAppointments();
void viewAvailableSlots();
void cancelAppointment();
int isSlotAvailable(int doctorId, int slotId, const char* date);
void updateSlotAvailability(int doctorId, int slotId, int available);

// Utility functions
int generateDoctorId();
int generatePatientId();
int generateAppointmentId();
void clearInputBuffer();
int getValidInt(const char* prompt);
void getValidString(char* buffer, int size, const char* prompt);

// Menu functions
void adminMenu();
void patientMenu();
void mainMenu();

// ---------------------- FILE HANDLING FUNCTIONS ----------------------

void loadData() {
    loadDoctors();
    loadPatients();
    loadAppointments();
}

void saveData() {
    saveDoctors();
    savePatients();
    saveAppointments();
}

void loadDoctors() {
    FILE* fp = fopen(DOCTOR_FILE, "r");
    if (fp == NULL) {
        return; // File doesn't exist yet
    }
    
    fscanf(fp, "%d\n", &doctorCount);
    for (int i = 0; i < doctorCount; i++) {
        fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%d\n",
               &doctors[i].id,
               doctors[i].name,
               doctors[i].specialty,
               doctors[i].phone,
               &doctors[i].slotCount);
        
        for (int j = 0; j < doctors[i].slotCount; j++) {
            fscanf(fp, "%d,%[^,],%d\n",
                   &doctors[i].slots[j].slotId,
                   doctors[i].slots[j].time,
                   &doctors[i].slots[j].isAvailable);
        }
    }
    fclose(fp);
}

void loadPatients() {
    FILE* fp = fopen(PATIENT_FILE, "r");
    if (fp == NULL) {
        return;
    }
    
    fscanf(fp, "%d\n", &patientCount);
    for (int i = 0; i < patientCount; i++) {
        fscanf(fp, "%d|%[^|]|%d|%[^|]|%[^|]|%[^\n]\n",
               &patients[i].id,
               patients[i].name,
               &patients[i].age,
               patients[i].gender,
               patients[i].phone,
               patients[i].address);
    }
    fclose(fp);
}

void loadAppointments() {
    FILE* fp = fopen(APPOINTMENT_FILE, "r");
    if (fp == NULL) {
        return;
    }
    
    fscanf(fp, "%d\n", &appointmentCount);
    for (int i = 0; i < appointmentCount; i++) {
        fscanf(fp, "%d|%d|%d|%d|%[^|]|%[^|]|%[^\n]\n",
               &appointments[i].id,
               &appointments[i].doctorId,
               &appointments[i].patientId,
               &appointments[i].slotId,
               appointments[i].date,
               appointments[i].time,
               appointments[i].status);
    }
    fclose(fp);
}

void saveDoctors() {
    FILE* fp = fopen(DOCTOR_FILE, "w");
    if (fp == NULL) {
        printf("\nError: Could not save doctor data!\n");
        return;
    }
    
    fprintf(fp, "%d\n", doctorCount);
    for (int i = 0; i < doctorCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%d\n",
                doctors[i].id,
                doctors[i].name,
                doctors[i].specialty,
                doctors[i].phone,
                doctors[i].slotCount);
        
        for (int j = 0; j < doctors[i].slotCount; j++) {
            fprintf(fp, "%d,%s,%d\n",
                    doctors[i].slots[j].slotId,
                    doctors[i].slots[j].time,
                    doctors[i].slots[j].isAvailable);
        }
    }
    fclose(fp);
}

void savePatients() {
    FILE* fp = fopen(PATIENT_FILE, "w");
    if (fp == NULL) {
        printf("\nError: Could not save patient data!\n");
        return;
    }
    
    fprintf(fp, "%d\n", patientCount);
    for (int i = 0; i < patientCount; i++) {
        fprintf(fp, "%d|%s|%d|%s|%s|%s\n",
                patients[i].id,
                patients[i].name,
                patients[i].age,
                patients[i].gender,
                patients[i].phone,
                patients[i].address);
    }
    fclose(fp);
}

void saveAppointments() {
    FILE* fp = fopen(APPOINTMENT_FILE, "w");
    if (fp == NULL) {
        printf("\nError: Could not save appointment data!\n");
        return;
    }
    
    fprintf(fp, "%d\n", appointmentCount);
    for (int i = 0; i < appointmentCount; i++) {
        fprintf(fp, "%d|%d|%d|%d|%s|%s|%s\n",
                appointments[i].id,
                appointments[i].doctorId,
                appointments[i].patientId,
                appointments[i].slotId,
                appointments[i].date,
                appointments[i].time,
                appointments[i].status);
    }
    fclose(fp);
}

// ---------------------- UTILITY FUNCTIONS ----------------------

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int getValidInt(const char* prompt) {
    int value;
    printf("%s", prompt);
    while (scanf("%d", &value) != 1) {
        clearInputBuffer();
        printf("Invalid input. Please enter a number: ");
    }
    clearInputBuffer();
    return value;
}

void getValidString(char* buffer, int size, const char* prompt) {
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline
}

int generateDoctorId() {
    int maxId = 1000;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id > maxId) maxId = doctors[i].id;
    }
    return maxId + 1;
}

int generatePatientId() {
    int maxId = 2000;
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id > maxId) maxId = patients[i].id;
    }
    return maxId + 1;
}

int generateAppointmentId() {
    int maxId = 3000;
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id > maxId) maxId = appointments[i].id;
    }
    return maxId + 1;
}

Doctor* findDoctorById(int id) {
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            return &doctors[i];
        }
    }
    return NULL;
}

Patient* findPatientById(int id) {
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            return &patients[i];
        }
    }
    return NULL;
}

// ---------------------- DOCTOR MANAGEMENT ----------------------

void addDoctor() {
    if (doctorCount >= MAX_DOCTORS) {
        printf("\nError: Maximum doctor limit reached!\n");
        return;
    }
    
    printf("\n========== ADD DOCTOR ==========\n");
    
    Doctor* d = &doctors[doctorCount];
    d->id = generateDoctorId();
    d->slotCount = 0;
    
    printf("Auto-generated Doctor ID: %d\n", d->id);
    getValidString(d->name, 50, "Enter Doctor Name: ");
    getValidString(d->specialty, 50, "Enter Specialty: ");
    getValidString(d->phone, 15, "Enter Phone Number: ");
    
    doctorCount++;
    saveDoctors();
    
    printf("\nDoctor added successfully! ID: %d\n", d->id);
}

void viewDoctors() {
    if (doctorCount == 0) {
        printf("\nNo doctors registered yet.\n");
        return;
    }
    
    printf("\n========== DOCTOR LIST ==========\n");
    printf("%-8s %-25s %-20s %-15s %-10s\n", "ID", "Name", "Specialty", "Phone", "Slots");
    printf("-------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < doctorCount; i++) {
        printf("%-8d %-25s %-20s %-15s %-10d\n",
               doctors[i].id,
               doctors[i].name,
               doctors[i].specialty,
               doctors[i].phone,
               doctors[i].slotCount);
    }
}

void setDoctorAvailability() {
    printf("\n========== SET DOCTOR AVAILABILITY ==========\n");
    
    viewDoctors();
    if (doctorCount == 0) return;
    
    int doctorId = getValidInt("\nEnter Doctor ID: ");
    Doctor* doc = findDoctorById(doctorId);
    
    if (doc == NULL) {
        printf("\nDoctor not found!\n");
        return;
    }
    
    printf("\nDoctor: %s (%s)\n", doc->name, doc->specialty);
    printf("Current slots: %d\n", doc->slotCount);
    
    int numSlots = getValidInt("\nHow many time slots to add? ");
    
    if (doc->slotCount + numSlots > MAX_SLOTS) {
        printf("\nCannot add %d slots. Maximum is %d (current: %d)\n", 
               numSlots, MAX_SLOTS, doc->slotCount);
        return;
    }
    
    for (int i = 0; i < numSlots; i++) {
        TimeSlot* slot = &doc->slots[doc->slotCount];
        slot->slotId = doc->slotCount + 1;
        slot->isAvailable = 1;
        
        printf("\nSlot %d:\n", slot->slotId);
        getValidString(slot->time, 20, "Enter Time (e.g., 09:00-10:00): ");
        
        doc->slotCount++;
    }
    
    saveDoctors();
    printf("\nTime slots added successfully!\n");
}

// ---------------------- PATIENT MANAGEMENT ----------------------

void registerPatient() {
    if (patientCount >= MAX_PATIENTS) {
        printf("\nError: Maximum patient limit reached!\n");
        return;
    }
    
    printf("\n========== REGISTER PATIENT ==========\n");
    
    Patient* p = &patients[patientCount];
    p->id = generatePatientId();
    
    printf("Auto-generated Patient ID: %d\n", p->id);
    getValidString(p->name, 50, "Enter Patient Name: ");
    p->age = getValidInt("Enter Age: ");
    getValidString(p->gender, 10, "Enter Gender (M/F/Other): ");
    getValidString(p->phone, 15, "Enter Phone Number: ");
    getValidString(p->address, 100, "Enter Address: ");
    
    patientCount++;
    savePatients();
    
    printf("\nPatient registered successfully! ID: %d\n", p->id);
}

void viewPatients() {
    if (patientCount == 0) {
        printf("\nNo patients registered yet.\n");
        return;
    }
    
    printf("\n========== PATIENT LIST ==========\n");
    printf("%-8s %-25s %-6s %-10s %-15s\n", "ID", "Name", "Age", "Gender", "Phone");
    printf("-------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < patientCount; i++) {
        printf("%-8d %-25s %-6d %-10s %-15s\n",
               patients[i].id,
               patients[i].name,
               patients[i].age,
               patients[i].gender,
               patients[i].phone);
    }
}

// ---------------------- APPOINTMENT MANAGEMENT ----------------------

int isSlotAvailable(int doctorId, int slotId, const char* date) {
    // Check if slot exists and is marked available in doctor's record
    Doctor* doc = findDoctorById(doctorId);
    if (doc == NULL || slotId < 1 || slotId > doc->slotCount) {
        return 0;
    }
    
    // Check if slot is already booked for this date
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].doctorId == doctorId &&
            appointments[i].slotId == slotId &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].status, "Cancelled") != 0) {
            return 0; // Already booked
        }
    }
    
    return 1;
}

void updateSlotAvailability(int doctorId, int slotId, int available) {
    Doctor* doc = findDoctorById(doctorId);
    if (doc != NULL && slotId >= 1 && slotId <= doc->slotCount) {
        doc->slots[slotId - 1].isAvailable = available;
        saveDoctors();
    }
}

void viewAvailableSlots() {
    printf("\n========== AVAILABLE TIME SLOTS ==========\n");
    
    viewDoctors();
    if (doctorCount == 0) return;
    
    int doctorId = getValidInt("\nEnter Doctor ID to view slots: ");
    Doctor* doc = findDoctorById(doctorId);
    
    if (doc == NULL) {
        printf("\nDoctor not found!\n");
        return;
    }
    
    if (doc->slotCount == 0) {
        printf("\nNo time slots set for this doctor.\n");
        return;
    }
    
    char date[15];
    getValidString(date, 15, "Enter Date (DD-MM-YYYY): ");
    
    printf("\nDoctor: %s (%s)\n", doc->name, doc->specialty);
    printf("\n%-8s %-20s %-15s\n", "Slot ID", "Time", "Status");
    printf("-----------------------------------------------\n");
    
    for (int i = 0; i < doc->slotCount; i++) {
        int available = isSlotAvailable(doctorId, doc->slots[i].slotId, date);
        printf("%-8d %-20s %-15s\n",
               doc->slots[i].slotId,
               doc->slots[i].time,
               available ? "Available" : "Booked");
    }
}

void bookAppointment() {
    if (appointmentCount >= MAX_APPOINTMENTS) {
        printf("\nError: Maximum appointment limit reached!\n");
        return;
    }
    
    printf("\n========== BOOK APPOINTMENT ==========\n");
    
    // Show patients
    viewPatients();
    if (patientCount == 0) {
        printf("\nNo patients registered. Please register first.\n");
        return;
    }
    
    int patientId = getValidInt("\nEnter Patient ID: ");
    Patient* patient = findPatientById(patientId);
    
    if (patient == NULL) {
        printf("\nPatient not found!\n");
        return;
    }
    
    // Show doctors
    viewDoctors();
    if (doctorCount == 0) {
        printf("\nNo doctors available.\n");
        return;
    }
    
    int doctorId = getValidInt("\nEnter Doctor ID: ");
    Doctor* doctor = findDoctorById(doctorId);
    
    if (doctor == NULL) {
        printf("\nDoctor not found!\n");
        return;
    }
    
    if (doctor->slotCount == 0) {
        printf("\nNo time slots available for this doctor.\n");
        return;
    }
    
    // Get date
    char date[15];
    getValidString(date, 15, "\nEnter Appointment Date (DD-MM-YYYY): ");
    
    // Show available slots
    printf("\nAvailable slots for Dr. %s on %s:\n", doctor->name, date);
    printf("\n%-8s %-20s %-15s\n", "Slot ID", "Time", "Status");
    printf("-----------------------------------------------\n");
    
    int hasAvailable = 0;
    for (int i = 0; i < doctor->slotCount; i++) {
        int available = isSlotAvailable(doctorId, doctor->slots[i].slotId, date);
        if (available) {
            printf("%-8d %-20s %-15s\n",
                   doctor->slots[i].slotId,
                   doctor->slots[i].time,
                   "Available");
            hasAvailable = 1;
        }
    }
    
    if (!hasAvailable) {
        printf("\nNo available slots for this date.\n");
        return;
    }
    
    // Select slot
    int slotId = getValidInt("\nEnter Slot ID to book: ");
    
    if (!isSlotAvailable(doctorId, slotId, date)) {
        printf("\nThis slot is not available!\n");
        return;
    }
    
    // Create appointment
    Appointment* apt = &appointments[appointmentCount];
    apt->id = generateAppointmentId();
    apt->doctorId = doctorId;
    apt->patientId = patientId;
    apt->slotId = slotId;
    strcpy(apt->date, date);
    strcpy(apt->time, doctor->slots[slotId - 1].time);
    strcpy(apt->status, "Scheduled");
    
    appointmentCount++;
    saveAppointments();
    
    printf("\nAppointment booked successfully!\n");
    printf("Appointment ID: %d\n", apt->id);
    printf("Patient: %s\n", patient->name);
    printf("Doctor: %s\n", doctor->name);
    printf("Date: %s\n", apt->date);
    printf("Time: %s\n", apt->time);
}

void viewAppointments() {
    if (appointmentCount == 0) {
        printf("\nNo appointments scheduled yet.\n");
        return;
    }
    
    printf("\n========== APPOINTMENT LIST ==========\n");
    printf("%-8s %-10s %-10s %-15s %-20s %-15s\n", 
           "Apt ID", "Patient", "Doctor", "Date", "Time", "Status");
    printf("--------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < appointmentCount; i++) {
        Patient* p = findPatientById(appointments[i].patientId);
        Doctor* d = findDoctorById(appointments[i].doctorId);
        
        printf("%-8d %-10s %-10s %-15s %-20s %-15s\n",
               appointments[i].id,
               p ? p->name : "Unknown",
               d ? d->name : "Unknown",
               appointments[i].date,
               appointments[i].time,
               appointments[i].status);
    }
}

void viewMyAppointments() {
    printf("\n========== VIEW MY APPOINTMENTS ==========\n");
    
    // Show patients
    viewPatients();
    if (patientCount == 0) {
        printf("\nNo patients registered.\n");
        return;
    }
    
    int patientId = getValidInt("\nEnter Patient ID: ");
    Patient* patient = findPatientById(patientId);
    
    if (patient == NULL) {
        printf("\nPatient not found!\n");
        return;
    }
    
    printf("\n========== APPOINTMENTS FOR %s ==========\n", patient->name);
    printf("%-8s %-20s %-15s %-20s %-15s\n", 
           "Apt ID", "Doctor", "Date", "Time", "Status");
    printf("--------------------------------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].patientId == patientId) {
            Doctor* d = findDoctorById(appointments[i].doctorId);
            
            printf("%-8d %-20s %-15s %-20s %-15s\n",
                   appointments[i].id,
                   d ? d->name : "Unknown",
                   appointments[i].date,
                   appointments[i].time,
                   appointments[i].status);
            found = 1;
        }
    }
    
    if (!found) {
        printf("\nNo appointments found for this patient.\n");
    }
}

void cancelAppointment() {
    printf("\n========== CANCEL APPOINTMENT ==========\n");
    
    viewAppointments();
    if (appointmentCount == 0) return;
    
    int aptId = getValidInt("\nEnter Appointment ID to cancel: ");
    
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == aptId) {
            if (strcmp(appointments[i].status, "Cancelled") == 0) {
                printf("\nThis appointment is already cancelled.\n");
                return;
            }
            
            strcpy(appointments[i].status, "Cancelled");
            saveAppointments();
            
            printf("\nAppointment cancelled successfully!\n");
            return;
        }
    }
    
    printf("\nAppointment not found!\n");
}

// ---------------------- MENU FUNCTIONS ----------------------

void adminMenu() {
    int choice;
    do {
        printf("\n\n========================================\n");
        printf("        ADMIN / STAFF MENU\n");
        printf("========================================\n");
        printf("  1. Add Doctor\n");
        printf("  2. View All Doctors\n");
        printf("  3. Set Doctor Availability\n");
        printf("  4. Register Patient\n");
        printf("  5. View All Patients\n");
        printf("  6. View All Appointments\n");
        printf("  7. Cancel Appointment\n");
        printf("  0. Back to Main Menu\n");
        printf("========================================\n");
        
        choice = getValidInt("Choose option: ");
        
        switch (choice) {
            case 1: addDoctor(); break;
            case 2: viewDoctors(); break;
            case 3: setDoctorAvailability(); break;
            case 4: registerPatient(); break;
            case 5: viewPatients(); break;
            case 6: viewAppointments(); break;
            case 7: cancelAppointment(); break;
            case 0: printf("\nReturning to main menu...\n"); break;
            default: printf("\nInvalid option!\n");
        }
    } while (choice != 0);
}

void patientMenu() {
    int choice;
    do {
        printf("\n\n========================================\n");
        printf("          PATIENT MENU\n");
        printf("========================================\n");
        printf("  1. Register as New Patient\n");
        printf("  2. View Available Doctors\n");
        printf("  3. View Available Time Slots\n");
        printf("  4. Book Appointment\n");
        printf("  5. View My Appointments\n");
        printf("  0. Back to Main Menu\n");
        printf("========================================\n");
        
        choice = getValidInt("Choose option: ");
        
        switch (choice) {
            case 1: registerPatient(); break;
            case 2: viewDoctors(); break;
            case 3: viewAvailableSlots(); break;
            case 4: bookAppointment(); break;
            case 5: viewMyAppointments(); break;
            case 0: printf("\nReturning to main menu...\n"); break;
            default: printf("\nInvalid option!\n");
        }
    } while (choice != 0);
}

void mainMenu() {
    int choice;
    do {
        printf("\n\n");
        printf("===========================================\n");
        printf("   CLINIC APPOINTMENT MANAGEMENT SYSTEM\n");
        printf("===========================================\n");
        printf("  1. Admin / Staff Menu\n");
        printf("  2. Patient Menu\n");
        printf("  0. Exit System\n");
        printf("===========================================\n");
        
        choice = getValidInt("Choose option: ");
        
        switch (choice) {
            case 1: adminMenu(); break;
            case 2: patientMenu(); break;
            case 0:
                saveData();
                printf("\nData saved successfully!\n");
                printf("Thank you for using the system. Goodbye!\n\n");
                break;
            default: printf("\nInvalid option!\n");
        }
    } while (choice != 0);
}

// ---------------------- MAIN FUNCTION ----------------------

int main() {
    printf("\n");
    printf("===========================================\n");
    printf("   CLINIC APPOINTMENT MANAGEMENT SYSTEM\n");
    printf("          Loading data...\n");
    printf("===========================================\n");
    
    loadData();
    
    printf("Loaded %d doctors, %d patients, %d appointments\n", 
           doctorCount, patientCount, appointmentCount);
    
    mainMenu();
    
    return 0;
}
