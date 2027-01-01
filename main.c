/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// PATIENT STRUCTURE
struct Patient {
    int id, age;
    char name[50], gender[15];
    char contact[20], reason[60];
};

// DOCTOR STRUCTURE
struct Doctor {
    int id;
    char name[50], specialization[50];
};

// APPOINTMENT STRUCTURE
struct Appointment {
    int id, patientId, doctorId;
    char date[20];
};

// BILL STRUCTURE
struct Bill {
    int id, patientId;
    float amount;
};

// GLOBAL RECORDS
struct Patient patients[MAX];
struct Doctor doctors[MAX];
struct Appointment appointments[MAX];
struct Bill bills[MAX];

int pc = 0, dc = 0, ac = 0, bc = 0;

// INPUT FUNCTIONS
void readText(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int readInt() {
    char line[100];
    int value;

    while (1) {
        if (!fgets(line, sizeof(line), stdin))
            return 0;

        if (sscanf(line, "%d", &value) == 1)
            return value;

        printf("Enter a valid number: ");
    }
}

float readFloat() {
    char line[100];
    float value;

    while (1) {
        if (!fgets(line, sizeof(line), stdin))
            return 0;

        if (sscanf(line, "%f", &value) == 1 && value >= 0)
            return value;

        printf("Enter a valid amount: ");
    }
}

// SAVE AND LOAD DATA
void saveData() {
    FILE *f;

    f = fopen("patients.dat", "wb");
    if (f) {
        fwrite(&pc, sizeof(int), 1, f);
        fwrite(patients, sizeof(struct Patient), pc, f);
        fclose(f);
    }

    f = fopen("doctors.dat", "wb");
    if (f) {
        fwrite(&dc, sizeof(int), 1, f);
        fwrite(doctors, sizeof(struct Doctor), dc, f);
        fclose(f);
    }

    f = fopen("appointments.dat", "wb");
    if (f) {
        fwrite(&ac, sizeof(int), 1, f);
        fwrite(appointments, sizeof(struct Appointment), ac, f);
        fclose(f);
    }

    f = fopen("bills.dat", "wb");
    if (f) {
        fwrite(&bc, sizeof(int), 1, f);
        fwrite(bills, sizeof(struct Bill), bc, f);
        fclose(f);
    }
}

void loadData() {
    FILE *f;

    f = fopen("patients.dat", "rb");
    if (f) {
        if (fread(&pc, sizeof(int), 1, f) != 1 ||
            pc < 0 || pc > MAX) pc = 0;
        else fread(patients, sizeof(struct Patient), pc, f);
        fclose(f);
    }

    f = fopen("doctors.dat", "rb");
    if (f) {
        if (fread(&dc, sizeof(int), 1, f) != 1 ||
            dc < 0 || dc > MAX) dc = 0;
        else fread(doctors, sizeof(struct Doctor), dc, f);
        fclose(f);
    }

    f = fopen("appointments.dat", "rb");
    if (f) {
        if (fread(&ac, sizeof(int), 1, f) != 1 ||
            ac < 0 || ac > MAX) ac = 0;
        else fread(appointments, sizeof(struct Appointment), ac, f);
        fclose(f);
    }

    f = fopen("bills.dat", "rb");
    if (f) {
        if (fread(&bc, sizeof(int), 1, f) != 1 ||
            bc < 0 || bc > MAX) bc = 0;
        else fread(bills, sizeof(struct Bill), bc, f);
        fclose(f);
    }
}

// FIND PATIENT
int findPatient(int id) {
    int i;
    for (i = 0; i < pc; i++)
        if (patients[i].id == id)
            return i;
    return -1;
}

// PATIENT REGISTRATION
void addPatient() {
    if (pc >= MAX) {
        printf("Patient storage is full!\n");
        return;
    }

    struct Patient p;

    printf("\nEnter Patient ID: ");
    p.id = readInt();

    if (findPatient(p.id) != -1) {
        printf("Patient ID already exists!\n");
        return;
    }

    printf("Enter Patient Name: ");
    readText(p.name, sizeof(p.name));

    printf("Enter Age: ");
    p.age = readInt();

    printf("Enter Gender: ");
    readText(p.gender, sizeof(p.gender));

    printf("Enter Contact Number: ");
    readText(p.contact, sizeof(p.contact));

    printf("Enter Reason for Visit: ");
    readText(p.reason, sizeof(p.reason));

    patients[pc++] = p;
    saveData();

    printf("\nPatient registered successfully!\n");
}

// VIEW PATIENTS
void viewPatients() {
    int i;

    if (pc == 0) {
        printf("\nNo patient records found!\n");
        return;
    }

    for (i = 0; i < pc; i++) {
        printf("\n-------------------------\n");
        printf("Patient ID: %d\n", patients[i].id);
        printf("Name: %s\n", patients[i].name);
        printf("Age: %d\n", patients[i].age);
        printf("Gender: %s\n", patients[i].gender);
        printf("Contact: %s\n", patients[i].contact);
        printf("Reason: %s\n", patients[i].reason);
    }
}

// SEARCH PATIENT
void searchPatient() {
    int id, i;

    printf("Enter Patient ID: ");
    id = readInt();

    i = findPatient(id);

    if (i == -1) {
        printf("Patient not found!\n");
        return;
    }

    printf("\nPatient Name: %s\n", patients[i].name);
    printf("Age: %d\n", patients[i].age);
    printf("Gender: %s\n", patients[i].gender);
    printf("Contact: %s\n", patients[i].contact);
    printf("Reason: %s\n", patients[i].reason);
}

// UPDATE PATIENT
void updatePatient() {
    int id, i;

    printf("Enter Patient ID to update: ");
    id = readInt();

    i = findPatient(id);

    if (i == -1) {
        printf("Patient not found!\n");
        return;
    }

    printf("Enter New Name: ");
    readText(patients[i].name, sizeof(patients[i].name));

    printf("Enter New Age: ");
    patients[i].age = readInt();

    printf("Enter New Gender: ");
    readText(patients[i].gender, sizeof(patients[i].gender));

    printf("Enter New Contact: ");
    readText(patients[i].contact, sizeof(patients[i].contact));

    printf("Enter New Reason: ");
    readText(patients[i].reason, sizeof(patients[i].reason));

    saveData();
    printf("Patient updated successfully!\n");
}

// DELETE PATIENT
void deletePatient() {
    int id, i, j;

    printf("Enter Patient ID to delete: ");
    id = readInt();

    i = findPatient(id);

    if (i == -1) {
        printf("Patient not found!\n");
        return;
    }

    for (j = i; j < pc - 1; j++)
        patients[j] = patients[j + 1];

    pc--;
    saveData();

    printf("Patient deleted successfully!\n");
}

// DOCTOR MANAGEMENT
void addDoctor() {
    int i;

    if (dc >= MAX) {
        printf("Doctor storage is full!\n");
        return;
    }

    printf("Enter Doctor ID: ");
    doctors[dc].id = readInt();

    for (i = 0; i < dc; i++) {
        if (doctors[i].id == doctors[dc].id) {
            printf("Doctor ID already exists!\n");
            return;
        }
    }

    printf("Enter Doctor Name: ");
    readText(doctors[dc].name, sizeof(doctors[dc].name));

    printf("Enter Specialization: ");
    readText(doctors[dc].specialization,
             sizeof(doctors[dc].specialization));

    dc++;
    saveData();

    printf("Doctor added successfully!\n");
}

void viewDoctors() {
    int i;

    if (dc == 0) {
        printf("No doctor records found!\n");
        return;
    }

    for (i = 0; i < dc; i++) {
        printf("\nDoctor ID: %d\n", doctors[i].id);
        printf("Name: %s\n", doctors[i].name);
        printf("Specialization: %s\n",
               doctors[i].specialization);
    }
}

// APPOINTMENT MANAGEMENT
void addAppointment() {
    int pid, did, i, found;

    if (ac >= MAX) {
        printf("Appointment storage is full!\n");
        return;
    }

    printf("Enter Appointment ID: ");
    appointments[ac].id = readInt();

    for (i = 0; i < ac; i++) {
        if (appointments[i].id == appointments[ac].id) {
            printf("Appointment ID already exists!\n");
            return;
        }
    }

    printf("Enter Patient ID: ");
    pid = readInt();

    if (findPatient(pid) == -1) {
        printf("Patient not found!\n");
        return;
    }

    printf("Enter Doctor ID: ");
    did = readInt();

    found = 0;
    for (i = 0; i < dc; i++)
        if (doctors[i].id == did)
            found = 1;

    if (!found) {
        printf("Doctor not found!\n");
        return;
    }

    appointments[ac].patientId = pid;
    appointments[ac].doctorId = did;

    printf("Enter Appointment Date (DD-MM-YYYY): ");
    readText(appointments[ac].date,
             sizeof(appointments[ac].date));

    ac++;
    saveData();

    printf("Appointment added successfully!\n");
}

void viewAppointments() {
    int i;

    if (ac == 0) {
        printf("No appointments found!\n");
        return;
    }

    for (i = 0; i < ac; i++) {
        printf("\nAppointment ID: %d\n", appointments[i].id);
        printf("Patient ID: %d\n", appointments[i].patientId);
        printf("Doctor ID: %d\n", appointments[i].doctorId);
        printf("Date: %s\n", appointments[i].date);
    }
}

// BILLING MANAGEMENT
void addBill() {
    int id, i;

    if (bc >= MAX) {
        printf("Billing storage is full!\n");
        return;
    }

    printf("Enter Bill ID: ");
    bills[bc].id = readInt();

    for (i = 0; i < bc; i++) {
        if (bills[i].id == bills[bc].id) {
            printf("Bill ID already exists!\n");
            return;
        }
    }

    printf("Enter Patient ID: ");
    id = readInt();

    if (findPatient(id) == -1) {
        printf("Patient not found!\n");
        return;
    }

    bills[bc].patientId = id;

    printf("Enter Bill Amount: ");
    bills[bc].amount = readFloat();

    bc++;
    saveData();

    printf("Bill generated successfully!\n");
}

void viewBills() {
    int i;

    if (bc == 0) {
        printf("No billing records found!\n");
        return;
    }

    for (i = 0; i < bc; i++) {
        printf("\nBill ID: %d\n", bills[i].id);
        printf("Patient ID: %d\n", bills[i].patientId);
        printf("Amount: %.2f\n", bills[i].amount);
    }
}

// MAIN MENU
int main() {
    int choice;

    loadData();

    do {
        printf("\n====================================\n");
        printf("      HOSPITAL MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1.  Patient Registration\n");
        printf("2.  View Patient Records\n");
        printf("3.  Search Patient\n");
        printf("4.  Update Patient\n");
        printf("5.  Delete Patient\n");
        printf("6.  Add Doctor\n");
        printf("7.  View Doctors\n");
        printf("8.  Add Appointment\n");
        printf("9.  View Appointments\n");
        printf("10. Generate Bill\n");
        printf("11. View Bills\n");
        printf("12. Exit\n");

        printf("\nEnter your choice: ");
        choice = readInt();

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: addDoctor(); break;
            case 7: viewDoctors(); break;
            case 8: addAppointment(); break;
            case 9: viewAppointments(); break;
            case 10: addBill(); break;
            case 11: viewBills(); break;

            case 12:
                saveData();
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 12);

    return 0;
}