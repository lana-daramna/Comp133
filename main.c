#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

void displayMainMenu();
void addBook(int bins[], double prices[], int *size);
void removeBook(int bins[], double prices[], int *size);
void searchForBook(int bins[], double prices[], int size);
void uploadDataFile(int bins[], double prices[], int *size);
void updateDataFile(int bins[], double prices[], int size);
void printBooks(int bins[], double prices[], int size);

int main() {
    int bins[MAXSIZE];
    double prices[MAXSIZE];
    int size = 0;
    int option;

    do {
        displayMainMenu();
        printf("Please select an operation (1-5): ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                addBook(bins, prices, &size);
                break;
            case 2:
                removeBook(bins, prices, &size);
                break;
            case 3:
                searchForBook(bins, prices, size);
                break;
            case 4:
                printBooks(bins, prices, size);
                break;
            case 5:
                updateDataFile(bins, prices, size);
                printf("Book information updated.\n");
                break;
            case 6:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }

        printf("\n");
    } while (option != 6);

    return 0;
}

void displayMainMenu() {
    printf("Main Menu:\n");
    printf("1- Add a Book\n");
    printf("2- Remove a Book\n");
    printf("3- Search for a Book\n");
    printf("4- Print Book List\n");
    printf("5- Update Data File\n");
    printf("6- Exit System\n");
}

void addBook(int bins[], double prices[], int *size) {
    if (*size >= MAXSIZE) {
        printf("Book list is full. Cannot add more books.\n");
        return;
    }

    int newBin;
    double newPrice;

    printf("Enter the bin number: ");
    scanf("%d", &newBin);

    // Check if the bin number already exists
    for (int i = 0; i < *size; i++) {
        if (bins[i] == newBin) {
            printf("Error: Bin number already exists.\n");
            return;
        }
    }

    printf("Enter the price: ");
    scanf("%lf", &newPrice);

    // Shift the elements to the right
    for (int i = *size - 1; i >= 0; i--) {
        bins[i + 1] = bins[i];
        prices[i + 1] = prices[i];
    }

    // Insert the new book at the beginning
    bins[0] = newBin;
    prices[0] = newPrice;

    (*size)++;
    printf("Book added successfully.\n");
}

void removeBook(int bins[], double prices[], int *size) {
    if (*size == 0) {
        printf("Book list is empty. Cannot remove any books.\n");
        return;
    }

    int binToRemove;
    int found = 0;
    int indexToRemove;

    printf("Enter the bin number to remove: ");
    scanf("%d", &binToRemove);

    // Find the index of the book to remove
    for (int i = 0; i < *size; i++) {
        if (bins[i] == binToRemove) {
            found = 1;
            indexToRemove = i;
            break;
        }
    }

    if (found) {
        // Shift the elements to the left
        for (int i = indexToRemove + 1; i < *size; i++) {
            bins[i - 1] = bins[i];
            prices[i - 1] = prices[i];
        }

        (*size)--;
        printf("Book removed successfully.\n");
    } else {
        printf("Error: Bin number not found.\n");
    }
}

void searchForBook(int bins[], double prices[], int size) {
    if (size == 0) {
        printf("Book list is empty. Cannot search for any books.\n");
        return;
    }

    int binToSearch;
    int found = 0;

    printf("Enter the bin number to search: ");
    scanf("%d", &binToSearch);

    // Search for the book
    for (int i = 0; i < size; i++) {
        if (bins[i] == binToSearch) {
            printf("Book found:\n");
            printf("Bin Number: %d\n", bins[i]);
            printf("Price: %.2f\n", prices[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error: Book not found.\n");
    }
}

void uploadDataFile(int bins[], double prices[], int *size) {
    FILE *file = fopen("books.txt", "r");
    if (file == NULL) {
        printf("Failed to open the data file.\n");
        return;
    }

    *size = 0;

    while ((*size < MAXSIZE) && fscanf(file, "%d%lf", &bins[*size], &prices[*size]) == 2) {
        (*size)++;
    }

    fclose(file);

    printf("Data file uploaded successfully.\n");
}

void updateDataFile(int bins[], double prices[], int size) {
    FILE *file = fopen("books.txt", "w");
    if (file == NULL) {
        printf("Failed to open the data file.\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        fprintf(file, "%d %.2f\n", bins[i], prices[i]);
    }

    fclose(file);
}

void printBooks(int bins[], double prices[], int size) {
    if (size == 0) {
        printf("Book list is empty.\n");
        return;
    }

    printf("Book List:\n");
    for (int i = 0; i < size; i++) {
        printf("Book %d:\n", i + 1);
        printf("Bin Number: %d\n", bins[i]);
        printf("Price: %.2f\n", prices[i]);
        printf("\n");
    }
}
