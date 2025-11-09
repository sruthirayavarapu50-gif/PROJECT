#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct patient {
    int id;
    char name[50];
    int age;
    char disease[50];
};

// Add Patient Record
void addPatient() {
    FILE *fp = fopen("hospital.txt", "a");
    struct patient p;

    printf("\nEnter Patient ID      : ");
    scanf("%d", &p.id);
    printf("Enter Patient Name    : ");
    scanf("%s", p.name);
    printf("Enter Age             : ");
    scanf("%d", &p.age);
    printf("Enter Disease         : ");
    scanf("%s", p.disease);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("\n✅ Patient Record Added Successfully!\n");
}

// Display All Patients
void displayPatients() {
    FILE *fp = fopen("hospital.txt", "r");
    struct patient p;

    if (!fp) {
        printf("\n❌ No Records Found!\n");
        return;
    }

    printf("\n----- Patient Records -----\n");
    while (fread(&p, sizeof(p), 1, fp)) {
        printf("ID      : %d\n", p.id);
        printf("Name    : %s\n", p.name);
        printf("Age     : %d\n", p.age);
        printf("Disease : %s\n", p.disease);
        printf("---------------------------\n");
    }
    fclose(fp);
}

// Search Patient by ID
void searchPatient() {
    FILE *fp = fopen("hospital.txt", "r");
    struct patient p;
    int id, found = 0;

    if (!fp) {
        printf("\n❌ No Records Found!\n");
        return;
    }

    printf("\nEnter Patient ID to Search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("\n✅ Patient Found!\n");
            printf("ID      : %d\n", p.id);
            printf("Name    : %s\n", p.name);
            printf("Age     : %d\n", p.age);
            printf("Disease : %s\n", p.disease);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("\n❌ Patient Not Found!\n");

    fclose(fp);
}

// Update Patient Record
void updatePatient() {
    FILE *fp = fopen("hospital.txt", "r");
    FILE *fp2 = fopen("temp.txt", "w");
    struct patient p;
    int id, found = 0;

    printf("\nEnter Patient ID to Update: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            found = 1;
            printf("\nEnter New Name    : ");
            scanf("%s", p.name);
            printf("Enter New Age     : ");
            scanf("%d", &p.age);
            printf("Enter New Disease : ");
            scanf("%s", p.disease);
        }
        fwrite(&p, sizeof(p), 1, fp2);
    }

    fclose(fp);
    fclose(fp2);

    remove("hospital.txt");
    rename("temp.txt", "hospital.txt");

    if (found)
        printf("\n✅ Patient Record Updated!\n");
    else
        printf("\n❌ Patient Not Found!\n");
}

// Delete Patient Record
void deletePatient() {
    FILE *fp = fopen("hospital.txt", "r");
    FILE *fp2 = fopen("temp.txt", "w");
    struct patient p;
    int id, found = 0;

    printf("\nEnter Patient ID to Delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id != id)
            fwrite(&p, sizeof(p), 1, fp2);
        else
            found = 1;
    }

    fclose(fp);
    fclose(fp2);

    remove("hospital.txt");
    rename("temp.txt", "hospital.txt");

    if (found)
        printf("\n✅ Patient Deleted Successfully!\n");
    else
        printf("\n❌ Patient Not Found!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n========= Hospital Patient Management System =========\n");
        printf("1. Add Patient\n");
        printf("2. Display Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient\n");
        printf("5. Delete Patient\n");
        printf("6. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: exit(0);
            default: printf("\n❌ Invalid Choice!\n");
        }
    }
    return 0;
}
