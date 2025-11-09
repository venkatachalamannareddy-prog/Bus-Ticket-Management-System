#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// Structure for passenger information
struct Passenger {
    int id;
    char name[50];
    int age;
    char gender;
    char busNumber[10];
    int seatNumber;
};

// Function declarations
void addBooking();
void viewBookings();
void searchBooking();
void deleteBooking();

int main() {
    int choice;

    while (1) {
        printf("\n============================================");
        printf("\n      BUS TICKET BOOKING SYSTEM");
        printf("\n============================================");
        printf("\n1. Book Ticket");
        printf("\n2. View All Bookings");
        printf("\n3. Search Booking by ID");
        printf("\n4. Delete Booking by ID");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBooking();
                break;
            case 2:
                viewBookings();
                break;
            case 3:
                searchBooking();
                break;
            case 4:
                deleteBooking();
                break;
            case 5:
                printf("\nExiting the program. Thank you!\n");
                exit(0);
            default:
                printf("\nInvalid choice. Try again!\n");
        }
    }
    return 0;
}

// Function to add a new booking
void addBooking() {
    struct Passenger p;
    FILE *fp = fopen("bookings.dat", "ab"); // append in binary mode

    if (fp == NULL) {
        printf("\nError opening file!");
        return;
    }

    printf("\nEnter Passenger ID: ");
    scanf("%d", &p.id);
    printf("Enter Name: ");
    scanf("%s", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Gender (M/F): ");
    scanf(" %c", &p.gender);
    printf("Enter Bus Number: ");
    scanf("%s", p.busNumber);
    printf("Enter Seat Number: ");
    scanf("%d", &p.seatNumber);

    fwrite(&p, sizeof(struct Passenger), 1, fp);
    fclose(fp);

    printf("\nTicket booked successfully!\n");
}

// Function to view all bookings
void viewBookings() {
    struct Passenger p;
    FILE *fp = fopen("bookings.dat", "rb");

    if (fp == NULL) {
        printf("\nNo bookings found!\n");
        return;
    }

    printf("\n============================================");
    printf("\n\tALL BUS BOOKINGS");
    printf("\n============================================");
    printf("\n%-5s %-15s %-5s %-7s %-10s %-5s",
           "ID", "Name", "Age", "Gender", "BusNo", "Seat");

    while (fread(&p, sizeof(struct Passenger), 1, fp)) {
        printf("\n%-5d %-15s %-5d %-7c %-10s %-5d",
               p.id, p.name, p.age, p.gender, p.busNumber, p.seatNumber);
    }

    fclose(fp);
    printf("\n============================================\n");
}

// Function to search booking by ID
void searchBooking() {
    struct Passenger p;
    FILE *fp = fopen("bookings.dat", "rb");
    int id, found = 0;

    if (fp == NULL) {
        printf("\nNo bookings found!\n");
        return;
    }

    printf("\nEnter Passenger ID to search: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(struct Passenger), 1, fp)) {
        if (p.id == id) {
            printf("\nBooking Found:\n");
            printf("ID: %d\nName: %s\nAge: %d\nGender: %c\nBus No: %s\nSeat No: %d\n",
                   p.id, p.name, p.age, p.gender, p.busNumber, p.seatNumber);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nNo booking found with ID %d\n", id);

    fclose(fp);
}

// Function to delete a booking by ID
void deleteBooking() {
    struct Passenger p;
    FILE *fp, *temp;
    int id, found = 0;

    fp = fopen("bookings.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("\nNo bookings to delete!\n");
        return;
    }

    printf("\nEnter Passenger ID to delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(struct Passenger), 1, fp)) {
        if (p.id == id) {
            printf("\nBooking with ID %d deleted successfully.\n", id);
            found = 1;
            continue; // skip writing this record
        }
        fwrite(&p, sizeof(struct Passenger), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("bookings.dat");
    rename("temp.dat", "bookings.dat");

    if (!found)
        printf("\nNo booking found with ID %d.\n", id);
}

