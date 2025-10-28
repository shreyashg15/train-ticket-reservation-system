#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STATIONS 10
#define MAX_TRAIN_NAME 50
#define MAX_NAME_LENGTH 50
#define MAX_SEATS 50
#define MAX_TRAINS 8

// Structure to store details of a reservation
struct Reservation {
    char name[MAX_NAME_LENGTH];
    int age;
    char gender;
    int stationFrom;
    int stationTo;
    float fare;
    int seatNumber;
    char reservationDate[11];
};

// Function to get station name based on station number
const char *getStationName(int stationNumber) {
    switch (stationNumber) {
        case 1:
            return "Ksr bengalore";
        case 2:
            return "yeshvantpura";
        case 3:
            return "mandya";
        case 4:
            return "mysore";
        case 5:
            return "chikka manglore";
        case 6:
            return "goa";
        case 7:
            return "mumbai";
        case 8:
            return "telangana";
        case 9:
            return "chennai";
        case 10:
            return "kerala";
        default:
            return "Unknown Station";
    }
}

// Array to keep track of seat availability for each train
int seatAvailability[MAX_TRAINS][MAX_SEATS] = {0}; // 1 indicates available, 0 indicates reserved

// 2D array to store train timings at each station
char trainTimings[MAX_STATIONS][MAX_TRAINS][10] = {
    {"08:00 AM", "09:30 AM", "10:45 AM", "12:15 PM", "01:30 PM", "03:00 PM", "04:30 PM", "06:00 PM"},
    {"08:05 AM", "09:35 AM", "10:50 AM", "12:20 PM", "01:35 PM", "04:05 PM", "05:35 PM", "07:05 PM"},
    {"09:05 AM", "10:35 AM", "11:50 AM", "01:20 PM", "02:35 PM", "05:05 PM", "06:35 PM", "08:05 PM"},
    {"09:15 AM", "11:25 AM", "12:50 PM", "02:20 PM", "03:35 PM", "07:05 PM", "09:35 PM", "10:05 PM"},
    {"10:00 AM", "01:35 PM", "01:50 PM", "03:20 PM", "05:35 PM", "09:05 PM", "11:35 PM", "12:05 AM"},
    {"12:05 PM", "03:35 PM", "03:50 PM", "05:20 PM", "08:35 PM", "12:05 AM", "01:35 AM", "03:05 AM"},
    {"03:05 PM", "10:35 PM", "08:50 PM", "08:20 PM", "10:35 PM", "03:05 AM", "03:35 AM", "05:05 AM"},
    {"10:05 PM", "12:35 AM", "12:50 AM", "12:20 PM", "01:35 AM", "07:05 AM", "05:35 AM", "08:05 AM"},
    {"12:05 AM", "03:35 AM", "03:50 AM", "03:20 PM", "04:35 AM", "08:05 AM", "08:35 AM", "10:05 AM"},
    {"03:05 AM", "07:35 AM", "08:50 AM", "07:20 PM", "08:35 AM", "12:05 PM", "10:35 AM", "12:05 PM"},
    {"08:05 AM", "09:35 AM", "10:50 AM", "12:20 AM", "11:35 AM", "03:05 PM", "01:35 PM", "04:05 PM"},
};

// Function to initialize all seats as available
void initializeSeats() {
    for (int i = 0; i < MAX_TRAINS; i++) {
        for (int j = 0; j < MAX_SEATS; j++) {
            seatAvailability[i][j] = 1; // Marking all seats as available
        }
    }
}

// Function to display station names
void displayStations() {
    // Display station names
    printf("Stations:\n");
    for (int i = 1; i <= MAX_STATIONS; i++) {
        printf("%d. %s\n", i, getStationName(i));
    }
}

// Function to view trains with timings at each station
void viewTrainsWithTimingsAtStations() {
    // Display train timings at each station
    printf("Train Timings at Each Station:\n");
    printf("Station\tShatabhi\tRaja Rani\tKutukudi\tMysuru\t\tBanglore\tOnde Bharat\tpassenger\tUnknown\n");

    for (int i = 0; i < MAX_STATIONS; i++) {
        printf("%d.\t", i + 1);
        for (int j = 0; j < MAX_TRAINS; j++) {
            printf("%s\t", trainTimings[i][j]);
        }
        printf("\n");
    }
}

// Function to display seat arrangement for a specific train
void displaySeatArrangement(int trainNumber) {
    // Display seat arrangement for a specific train
    printf("Seat Arrangement for Train %c:\n", 'X' + trainNumber - 1);
    printf("------------------------------------------------------------------------------------|\n");
    printf("|  Lower Berth  |  Middle Berth  |  Upper Berth    |  Lower Berth   |  Upper Berth  |\n");
    printf("|-----------------------------------------------------------------------------------|\n");

    for (int i = 0; i < MAX_SEATS; i += 5) {
        printf("|       %2d      |       %2d       |       %2d       |       %2d       |       %2d       |\n",
               i + 1, i + 2, i + 3, i + 4, i + 5);
    }

    printf("------------------------------------------------------------------------------------\n");
}

// Function to check seat availability for a specific train
int checkAvailability(int trainNumber, int seatNumber) {
    return seatAvailability[trainNumber - 1][seatNumber - 1];
}

// Function to calculate fare based on stations
float calculateFare(int fromStation, int toStation) {
    return 50.0 * abs(toStation - fromStation);
}

// Function to reserve a ticket
void reserveTicket(struct Reservation *reservations, int *numReservations) {
    // Reserve a ticket
    int trainNumber;
    printf("Enter the train number: ");
    scanf("%d", &trainNumber);

    if (trainNumber < 1 || trainNumber > 8) { // Updated to 8 for additional trains
        printf("Invalid train number. Please select a valid train.\n");
        return;
    }

    int availableSeats = 0;
    for (int i = 0; i < MAX_SEATS; i++) {
        if (seatAvailability[trainNumber - 1][i]) {
            availableSeats++;
        }
    }

    if (availableSeats > 0) {
        printf("Available seats for Train %c:\n", 'X' + trainNumber - 1);

        for (int i = 0; i < MAX_SEATS; i++) {
            if (seatAvailability[trainNumber - 1][i]) {
                printf("%d ", i + 1);
            }
        }

        printf("\n");

        // Input the "from" station
        int fromStation;
        printf("Enter the station from (1-10): ");
        scanf("%d", &fromStation);

        // Input the "to" station
        int toStation;
        printf("Enter the station to (1-10): ");
        scanf("%d", &toStation);

        printf("Traveling from %s to %s\n", getStationName(fromStation), getStationName(toStation));

        float fare = calculateFare(fromStation, toStation);
        printf("Fare for the journey: %.2f\n", fare);

        int numSeats;
        printf("Enter the number of seats to reserve (available seats: %d): ", availableSeats);
        scanf("%d", &numSeats);

        if (numSeats > 0 && numSeats <= availableSeats) {
            char date[11];
            printf("Enter the reservation date (dd-mm-yyyy): ");
            scanf("%s", date);

            for (int i = 0; i < numSeats; i++) {
                int seatNumber;
                printf("Enter the seat number to reserve: ");
                scanf("%d", &seatNumber);

                if (seatNumber < 1 || seatNumber > MAX_SEATS || !checkAvailability(trainNumber, seatNumber)) {
                    printf("Invalid seat selection. Please choose an available seat.\n");
                    return;
                }

                seatAvailability[trainNumber - 1][seatNumber - 1] = 0; // Mark seat as reserved

                strcpy(reservations[*numReservations + i].name, ""); // Initialize name to empty string

                printf("Enter your name for Seat %d: ", seatNumber);
                scanf("%s", reservations[*numReservations + i].name);

                reservations[*numReservations + i].age = 0; // Initialize age to 0

                printf("Enter your age for Seat %d: ", seatNumber);
                scanf("%d", &reservations[*numReservations + i].age);

                reservations[*numReservations + i].gender = ' '; // Initialize gender to a space

                printf("Enter your gender (M/F) for Seat %d: ", seatNumber);
                scanf(" %c", &reservations[*numReservations + i].gender);

                reservations[*numReservations + i].stationFrom = fromStation;

                printf("Enter the station to travel to (1-10) for Seat %d: ", seatNumber);
                scanf("%d", &reservations[*numReservations + i].stationTo);

                reservations[*numReservations + i].fare = fare;
                reservations[*numReservations + i].seatNumber = seatNumber;
                strcpy(reservations[*numReservations + i].reservationDate, date);
            }

            printf("Tickets reserved successfully!\n");
            *numReservations += numSeats;
        } else {
            printf("Invalid number of seats.\n");
        }
    } else {
        printf("Sorry, no seats are available for the selected train.\n");
    }
}

// Function to display details of reservations
void displayDetails(struct Reservation *reservations, int numReservations) {
    // Display reservation details
    printf("Reservation Details:\n");

    if (numReservations > 0) {
        for (int i = 0; i < numReservations; i++) {
            printf("Reservation %d:\n", i + 1);
            printf("Name: %s\n", reservations[i].name);
            printf("Age: %d\n", reservations[i].age);
            printf("Gender: %c\n", reservations[i].gender);
            printf("From Station: %d - %s\n", reservations[i].stationFrom, getStationName(reservations[i].stationFrom));
            printf("To Station: %d - %s\n", reservations[i].stationTo, getStationName(reservations[i].stationTo));
            printf("Fare: %.2f\n", reservations[i].fare);
            printf("Seat Number: %d\n", reservations[i].seatNumber);
            printf("Reservation Date: %s\n", reservations[i].reservationDate);
            printf("\n");
        }
    } else {
        printf("No seats are reserved.\n");
    }
}

// Function to cancel a reserved ticket
void cancelTicket(struct Reservation *reservations, int *numReservations) {
    // Cancel a reserved ticket
    int cancelIndex;
    printf("Enter the reservation number to cancel: ");
    scanf("%d", &cancelIndex);

    if (cancelIndex >= 1 && cancelIndex <= *numReservations) {
        int trainNumberToCancel = reservations[cancelIndex - 1].seatNumber - 1;
        int seatNumberToCancel = reservations[cancelIndex - 1].seatNumber - 1;
        seatAvailability[trainNumberToCancel][seatNumberToCancel] = 1;

        for (int i = cancelIndex - 1; i < *numReservations - 1; i++) {
            reservations[i] = reservations[i + 1];
        }
        (*numReservations)--;
        printf("Ticket canceled successfully!\n");
    } else {
        printf("Invalid reservation number.\n");
    }
}

int main() {
    // Main function
    struct Reservation reservations[MAX_SEATS];
    int numReservations = 0;
    int choice;

    initializeSeats(); // Initialize all seats as available

    do {
        // Display menu and take user input
        printf("\nRailway Ticket Reservation System\n");
        printf("1. Display Stations\n");
        printf("2. View Train Timings at Each Station\n");
        printf("3. Display Seat Arrangement\n");
        printf("4. Reserve a Ticket\n");
        printf("5. Display Reservation Details\n");
        printf("6. Cancel a Reserved Ticket\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayStations();
                break;
            case 2:
                viewTrainsWithTimingsAtStations();
                break;
            case 3: {
                int trainNumber;
                printf("Enter the train number to display seat arrangement: ");
                scanf("%d", &trainNumber);
                displaySeatArrangement(trainNumber);
                break;
            }
            case 4:
                reserveTicket(reservations, &numReservations);
                break;
            case 5:
                displayDetails(reservations, numReservations);
                break;
            case 6:
                cancelTicket(reservations, &numReservations);
                break;
            case 7:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
        }
    } while (choice != 7);

    return 0;
}
