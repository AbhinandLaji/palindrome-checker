// Even simpler C program using head AND tail pointers
// Much easier for beginners!

#include <stdio.h>    // For input/output functions
#include <stdlib.h>   // For memory allocation
#include <string.h>   // For string functions

// Simple structure for our doubly linked list node
struct Node {
    char letter;           // Store one letter
    struct Node* next;     // Points to next letter
    struct Node* prev;     // Points to previous letter
};

// Global pointers to make code simpler
struct Node* head = NULL;    // Points to first node
struct Node* tail = NULL;    // Points to last node

// Function to create one new node with a letter
struct Node* createNode(char letter) {
    // Ask for memory to store one node
    struct Node* newNode = malloc(sizeof(struct Node));
    
    // Put the letter in the node
    newNode->letter = letter;
    newNode->next = NULL;    // No next node yet
    newNode->prev = NULL;    // No previous node yet
    
    return newNode;          // Give back the new node
}

// Function to add a letter at the end - Much simpler now!
void addLetter(char letter) {
    // Create a new node with this letter
    struct Node* newNode = createNode(letter);
    
    // If list is empty, this becomes both head and tail
    if (head == NULL) {
        head = newNode;
        tail = newNode;
        return;
    }
    
    // If list has nodes, add to the end using tail pointer
    tail->next = newNode;      // Current last node points to new node
    newNode->prev = tail;      // New node points back to current last
    tail = newNode;            // Update tail to point to new last node
}

// Function to print all letters in our list
void printLetters() {
    printf("Letters: ");
    struct Node* current = head;
    
    while (current != NULL) {
        printf("%c ", current->letter);
        current = current->next;
    }
    printf("\n");
}

// Function to check if word is palindrome - Super simple now!
int checkPalindrome() {
    // If list is empty, it's a palindrome
    if (head == NULL) {
        return 1;
    }
    
    // Start comparing from both ends using head and tail
    struct Node* front = head;    // Start from beginning
    struct Node* back = tail;     // Start from end (no need to find it!)
    
    // Keep comparing until we meet in the middle
    while (front != back && front->prev != back) {
        // If letters don't match, not a palindrome
        if (front->letter != back->letter) {
            return 0;  // Not palindrome
        }
        
        // Move towards center
        front = front->next;  // Move forward from head
        back = back->prev;    // Move backward from tail
    }
    
    return 1;  // It's a palindrome!
}

// Function to count how many letters we have
int countLetters() {
    int count = 0;
    struct Node* current = head;
    
    while (current != NULL) {
        count++;
        current = current->next;
    }
    
    return count;
}

// Function to clean up memory (very important!)
void cleanup() {
    while (head != NULL) {
        struct Node* temp = head;
        head = head->next;
        free(temp);  // Give back the memory
    }
    tail = NULL;  // Reset tail pointer too
}

// Main function - where our program starts
int main() {
    char word[50];             // Space to store the word
    
    // Ask user for a word
    printf("Enter a word: ");
    scanf("%s", word);
    
    // Add each letter to our list - much simpler now!
    for (int i = 0; i < strlen(word); i++) {
        addLetter(word[i]);
    }
    
    // Show what we stored
    printLetters();
    
    // Check if it's a palindrome - no parameters needed!
    if (checkPalindrome()) {
        printf("'%s' is a palindrome! It reads the same forwards and backwards.\n", word);
    } else {
        printf("'%s' is not a palindrome.\n", word);
    }
    
    // Show how many letters
    printf("Number of letters: %d\n", countLetters());
    
    // Clean up memory before ending
    cleanup();
    
    printf("Program finished successfully!\n");
    return 0;
}