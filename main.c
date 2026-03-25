/*  
CINEX: Movie Ticket Booking System 
Student Name: NIVRITI.A
Register No: 25BCE5273
*/ 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHOWS 3
#define ROWS 5
#define COLS 10
#define MAX_SEATS 10

// Structure for booking
struct Booking {
    int bookingID;
    char customerName[50];
    int showID;
    int seatCount;
    int seats[MAX_SEATS];
    float totalAmount;
};

// Global variables
int seats[SHOWS][ROWS][COLS] = {0};
int bookingCounter = 1000;

// Function declarations
void initializeShows();
void displayShows();
void displaySeats(int showID);
int validateSeat(int showID, int row, int col);
float calculateTotal(int showID, int seatCount);
void bookTicket();
void saveBookingToFile(struct Booking b);
void viewBooking();
void occupancyReport();

int main() {

    int choice;

    initializeShows();

    do {
        printf("\n========================================\n");
        printf("        CineX Movie Ticket Booking      \n");
        printf("========================================\n");
        printf("1. Display Shows\n");
        printf("2. Book Ticket\n");
        printf("3. View Booking\n");
        printf("4. Occupancy Report\n");
        printf("5. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n');
            continue;
        }

        switch(choice) {

            case 1:
                displayShows();
                break;

            case 2:
                bookTicket();
                break;

            case 3:
                viewBooking();
                break;

            case 4:
                occupancyReport();
                break;

            case 5:
                printf("Thank you for using CineX!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while(choice != 5);

    return 0;
}

void initializeShows() {
    printf("CineX System Initialized Successfully!\n");
}

void displayShows() {
    printf("\nAvailable Shows:\n");
    printf("1. Leo - Rs.150\n");
    printf("2. Jailer - Rs.180\n");
    printf("3. Vikram - Rs.200\n");
}

void displaySeats(int showID) {
    printf("\nSeat Layout (0 = Available, 1 = Booked)\n");

    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            printf("%d ", seats[showID - 1][i][j]);
        }
        printf("\n");
    }
}

int validateSeat(int showID, int row, int col) {

    if(row < 0 || row >= ROWS || col < 0 || col >= COLS)
        return 0;

    if(seats[showID - 1][row][col] == 1)
        return 0;

    return 1;
}

float calculateTotal(int showID, int seatCount) {

    float price;

    if(showID == 1)
        price = 150;
    else if(showID == 2)
        price = 180;
    else
        price = 200;

    return price * seatCount;
}

void bookTicket() {

    struct Booking b;

    displayShows();

    printf("Enter Show ID: ");
    scanf("%d", &b.showID);

    if(b.showID < 1 || b.showID > SHOWS) {
        printf("Invalid Show ID!\n");
        return;
    }

    displaySeats(b.showID);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", b.customerName);

    printf("Enter number of seats (max 10): ");
    scanf("%d", &b.seatCount);

    if(b.seatCount <= 0 || b.seatCount > MAX_SEATS) {
        printf("Invalid seat count!\n");
        return;
    }

    for(int i = 0; i < b.seatCount; i++) {

        int row, col;

        printf("Enter row (0-4) and column (0-9): ");
        scanf("%d %d", &row, &col);

        if(validateSeat(b.showID, row, col)) {
            seats[b.showID - 1][row][col] = 1;
            b.seats[i] = row * 10 + col;
        } else {
            printf("Invalid or already booked seat! Try again.\n");
            i--;
        }
    }

    b.totalAmount = calculateTotal(b.showID, b.seatCount);
    b.bookingID = ++bookingCounter;

    printf("\nBooking Successful!\n");
    printf("Booking ID: %d\n", b.bookingID);
    printf("Total Amount: Rs.%.2f\n", b.totalAmount);

    saveBookingToFile(b);
}

void saveBookingToFile(struct Booking b) {

    FILE *fp = fopen("bookings.txt", "a");

    if(fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "%d,%s,%d,%d,%.2f\n",
            b.bookingID,
            b.customerName,
            b.showID,
            b.seatCount,
            b.totalAmount);

    fclose(fp);

    printf("Booking saved to file successfully.\n");
}

void viewBooking() {

    int id;
    struct Booking b;

    printf("Enter Booking ID to search: ");
    scanf("%d", &id);

    FILE *fp = fopen("bookings.txt", "r");

    if(fp == NULL) {
        printf("No bookings found!\n");
        return;
    }

    int found = 0;

    while(fscanf(fp, "%d,%[^,],%d,%d,%f\n",
          &b.bookingID,
          b.customerName,
          &b.showID,
          &b.seatCount,
          &b.totalAmount) != EOF) {

        if(b.bookingID == id) {
            printf("\nBooking Found!\n");
            printf("Customer Name: %s\n", b.customerName);
            printf("Show ID: %d\n", b.showID);
            printf("Seats Booked: %d\n", b.seatCount);
            printf("Total Amount: Rs.%.2f\n", b.totalAmount);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Booking ID not found!\n");

    fclose(fp);
}

void occupancyReport() {

    for(int s = 0; s < SHOWS; s++) {

        int booked = 0;

        for(int i = 0; i < ROWS; i++) {
            for(int j = 0; j < COLS; j++) {
                if(seats[s][i][j] == 1)
                    booked++;
            }
        }

        int total = ROWS * COLS;
        int available = total - booked;
        float percentage = (booked * 100.0) / total;

        printf("\nShow %d Report:\n", s + 1);
        printf("Total Seats: %d\n", total);
        printf("Booked Seats: %d\n", booked);
        printf("Available Seats: %d\n", available);
        printf("Occupancy: %.2f%%\n", percentage);
    }
}