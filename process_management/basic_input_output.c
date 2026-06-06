
#include <stdio.h>
#include <string.h> // Required for strlen and strcspn functions

#define MAX_LENGTH 100

int main() {
    char user_string[MAX_LENGTH];

    // Prompt the user for input
    printf("Enter a string: ");
    fflush(stdout); // Ensures the prompt is displayed before input

    // Read the string from the user safely
    // fgets reads up to MAX_LENGTH-1 characters or until a newline is encountered
    if (fgets(user_string, MAX_LENGTH, stdin) != NULL) {

        // Remove the trailing newline character added by fgets
        // strcspn calculates the length of the string before the first newline
        user_string[strcspn(user_string, "\n")] = '\0';

        // Output the string back to the user
        printf("You entered: %s\n", user_string);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}
