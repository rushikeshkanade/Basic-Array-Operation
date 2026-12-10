#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function prototypes
void clearInputBuffer(void);
void printArray(const int arr[], int n);
void bubbleSort(int arr[], int n);
int linearSearch(const int arr[], int n, int key);
int binarySearch(const int arr[], int n, int key);
void reverseString(char str[]);
int isPalindrome(const char str[]);

int main(void) {
    int choice;
    int arr[MAX_SIZE], n, key, index;
    char str[MAX_SIZE];

    while (1) {
        printf("\n=========================================\n");
        printf("  Arrays & String Manipulation Program\n");
        printf("=========================================\n");
        printf("1. Sort an Array (Bubble Sort)\n");
        printf("2. Search in Array (Linear Search)\n");
        printf("3. Search in Array (Binary Search - auto-sorts first)\n");
        printf("4. Reverse a String\n");
        printf("5. Check String Palindrome\n");
        printf("6. Exit\n");
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("Enter number of elements (1-%d): ", MAX_SIZE);
                scanf("%d", &n);
                if (n <= 0 || n > MAX_SIZE) {
                    printf("Invalid array size.\n");
                    clearInputBuffer();
                    break;
                }
                printf("Enter %d integers: ", n);
                for (int i = 0; i < n; i++) {
                    scanf("%d", &arr[i]);
                }
                clearInputBuffer();

                printf("Original Array: ");
                printArray(arr, n);

                bubbleSort(arr, n);
                printf("Sorted Array:   ");
                printArray(arr, n);
                break;

            case 2:
                printf("Enter number of elements (1-%d): ", MAX_SIZE);
                scanf("%d", &n);
                if (n <= 0 || n > MAX_SIZE) {
                    printf("Invalid array size.\n");
                    clearInputBuffer();
                    break;
                }
                printf("Enter %d integers: ", n);
                for (int i = 0; i < n; i++) {
                    scanf("%d", &arr[i]);
                }
                printf("Enter element to search: ");
                scanf("%d", &key);
                clearInputBuffer();

                index = linearSearch(arr, n, key);
                if (index != -1) {
                    printf("Element %d found at index %d (position %d).\n", key, index, index + 1);
                } else {
                    printf("Element %d not found in the array.\n", key);
                }
                break;

            case 3:
                printf("Enter number of elements (1-%d): ", MAX_SIZE);
                scanf("%d", &n);
                if (n <= 0 || n > MAX_SIZE) {
                    printf("Invalid array size.\n");
                    clearInputBuffer();
                    break;
                }
                printf("Enter %d integers: ", n);
                for (int i = 0; i < n; i++) {
                    scanf("%d", &arr[i]);
                }
                printf("Enter element to search: ");
                scanf("%d", &key);
                clearInputBuffer();

                bubbleSort(arr, n);
                printf("Sorted Array for Binary Search: ");
                printArray(arr, n);

                index = binarySearch(arr, n, key);
                if (index != -1) {
                    printf("Element %d found at index %d (position %d) in sorted array.\n", key, index, index + 1);
                } else {
                    printf("Element %d not found in the array.\n", key);
                }
                break;

            case 4:
                printf("Enter a string: ");
                if (fgets(str, sizeof(str), stdin) != NULL) {
                    size_t len = strlen(str);
                    if (len > 0 && str[len - 1] == '\n') {
                        str[len - 1] = '\0';
                    }
                    reverseString(str);
                    printf("Reversed String: %s\n", str);
                }
                break;

            case 5:
                printf("Enter a string: ");
                if (fgets(str, sizeof(str), stdin) != NULL) {
                    size_t len = strlen(str);
                    if (len > 0 && str[len - 1] == '\n') {
                        str[len - 1] = '\0';
                    }
                    if (strlen(str) == 0) {
                        printf("Empty string entered.\n");
                    } else if (isPalindrome(str)) {
                        printf("\"%s\" is a Palindrome.\n", str);
                    } else {
                        printf("\"%s\" is NOT a Palindrome.\n", str);
                    }
                }
                break;

            case 6:
                printf("Exiting program. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please select between 1 and 6.\n");
        }
    }

    return 0;
}

// Clears remaining characters from stdin
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Prints array elements
void printArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Sorts array in ascending order using Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break; // Array is already sorted
        }
    }
}

// Searches for key using Linear Search; returns index or -1
int linearSearch(const int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

// Searches for key in a sorted array using Binary Search; returns index or -1
int binarySearch(const int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// Reverses a string in place
void reverseString(char str[]) {
    int left = 0;
    int right = (int)strlen(str) - 1;
    while (left < right) {
        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;
        left++;
        right--;
    }
}

// Checks if a string is a palindrome (case-insensitive); returns 1 if true, 0 otherwise
int isPalindrome(const char str[]) {
    int left = 0;
    int right = (int)strlen(str) - 1;
    while (left < right) {
        if (tolower((unsigned char)str[left]) != tolower((unsigned char)str[right])) {
            return 0;
        }
        left++;
        right--;
    }
    return 1;
}