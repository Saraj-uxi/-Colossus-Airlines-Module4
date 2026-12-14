#include <stdio.h>
#include <string.h>

#define SEATS 12

typedef struct {
    int number;
    int reserved;
    char name[50];
} Seat;

// Save reservations to a file
int saveReservations(Seat seats[]) {
    FILE *file = fopen("reservations.txt", "w");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    for (int i = 0; i < SEATS; i++) {
        if (seats[i].reserved) {
            fprintf(file, "%d %s\n",
                    seats[i].number, seats[i].name);
        }
    }

    return fclose(file) == 0;
}

// Load previous reservations
void loadReservations(Seat seats[]) {
    FILE *file = fopen("reservations.txt", "r");

    if (file == NULL) {
        printf("No previous reservations found.\n");
        return;
    }

    int number;
    char name[50];

    while (fscanf(file, "%d %49[^\n]", &number, name) == 2) {
        if (number >= 1 && number <= SEATS) {
            seats[number - 1].reserved = 1;
            strcpy(seats[number - 1].name, name);
        }
    }

    fclose(file);
    printf("Previous reservations loaded successfully.\n");
}

// Display all seats
void displaySeats(Seat seats[]) {
    printf("\n--- Seat Information ---\n");

    for (int i = 0; i < SEATS; i++) {
        if (seats[i].reserved) {
            printf("Seat %d: Reserved by %s\n",
                   seats[i].number, seats[i].name);
        } else {
            printf("Seat %d: Available\n", seats[i].number);
        }
    }
}

int main(void) {
    Seat seats[SEATS] = {0};
    int choice, number;

    for (int i = 0; i < SEATS; i++) {
        seats[i].number = i + 1;
    }

    printf("Welcome to Colossus Airlines!\n");

    loadReservations(seats);

    do {
        printf("\n--- Colossus Airlines ---\n");
        printf("1. Display all seats\n");
        printf("2. Reserve a seat\n");
        printf("3. Cancel a reservation\n");
        printf("4. Show available seat count\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
                displaySeats(seats);
                break;

            case 2:
                printf("Enter seat number (1-12): ");

                if (scanf("%d", &number) != 1)
                    return 1;

                if (number < 1 || number > SEATS) {
                    printf("Invalid seat number.\n");
                } else if (seats[number - 1].reserved) {
                    printf("Seat already reserved.\n");
                } else {
                    printf("Enter passenger name: ");

                    if (scanf(" %49[^\n]",
                              seats[number - 1].name) != 1)
                        return 1;

                    seats[number - 1].reserved = 1;

                    if (saveReservations(seats)) {
                        printf("Reservation saved successfully!\n");
                    } else {
                        printf("Error saving reservation.\n");
                    }
                }
                break;

            case 3:
                printf("Enter seat number to cancel: ");

                if (scanf("%d", &number) != 1)
                    return 1;

                if (number < 1 || number > SEATS) {
                    printf("Invalid seat number.\n");
                } else if (!seats[number - 1].reserved) {
                    printf("Seat is already available.\n");
                } else {
                    seats[number - 1].reserved = 0;
                    seats[number - 1].name[0] = '\0';

                    if (saveReservations(seats)) {
                        printf("Reservation canceled successfully.\n");
                    } else {
                        printf("Error saving cancellation.\n");
                    }
                }
                break;

            case 4: {
                int count = 0;

                for (int i = 0; i < SEATS; i++) {
                    if (!seats[i].reserved)
                        count++;
                }

                printf("Available seats: %d\n", count);
                break;
            }

            case 5:
                printf("Thank you for choosing Colossus Airlines!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 5);

    return 0;
}