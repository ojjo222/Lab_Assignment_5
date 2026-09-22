#include <stdio.h>
#include <stdlib.h>

// Node structure for Doubly Linked List
struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

// Global head pointer
struct Node* head = NULL;

// Helper function to create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// 1. Insert at front
void insertFront(int value) {
    struct Node* newNode = createNode(value);
    if (!newNode) return;

    if (head == NULL) {
        head = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    printf("Successfully inserted %d at the front.\n", value);
}

// 2. Insert at last
void insertLast(int value) {
    struct Node* newNode = createNode(value);
    if (!newNode) return;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->prev = temp;
    }
    printf("Successfully inserted %d at the end.\n", value);
}

// 3. Insert at any position (1-based index)
void insertAtPosition(int value, int pos) {
    if (pos < 1) {
        printf("Invalid position! Position should be >= 1.\n");
        return;
    }
    if (pos == 1) {
        insertFront(value);
        return;
    }

    struct Node* temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position out of bounds!\n");
        return;
    }

    struct Node* newNode = createNode(value);
    if (!newNode) return;

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL) {
        temp->next->prev = newNode;
    }
    temp->next = newNode;

    printf("Successfully inserted %d at position %d.\n", value, pos);
}

// 4. Delete at front
void deleteFront() {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;
    int val = temp->data;

    head = head->next;
    if (head != NULL) {
        head->prev = NULL;
    }
    free(temp);
    printf("Deleted node with value: %d from the front.\n", val);
}

// 5. Delete at last
void deleteLast() {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;
    if (temp->next == NULL) {
        int val = temp->data;
        head = NULL;
        free(temp);
        printf("Deleted node with value: %d from the end.\n", val);
        return;
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }

    int val = temp->data;
    temp->prev->next = NULL;
    free(temp);
    printf("Deleted node with value: %d from the end.\n", val);
}

// 6. Delete at any position (1-based index)
void deleteAtPosition(int pos) {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return;
    }
    if (pos < 1) {
        printf("Invalid position! Position should be >= 1.\n");
        return;
    }
    if (pos == 1) {
        deleteFront();
        return;
    }

    struct Node* temp = head;
    for (int i = 1; i < pos && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position out of bounds!\n");
        return;
    }

    int val = temp->data;
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    free(temp);
    printf("Deleted node with value: %d from position %d.\n", val, pos);
}

// 7. Delete by value
void deleteByValue(int value) {
    if (head == NULL) {
        printf("List is empty! Nothing to delete.\n");
        return;
    }

    struct Node* temp = head;
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Value %d not found in the list.\n", value);
        return;
    }

    if (temp == head) {
        deleteFront();
        return;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }
    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }

    free(temp);
    printf("Deleted node with value: %d.\n", value);
}

// Function to display the Doubly Linked List
void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Doubly Linked List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, val, pos;

    while (1) {
        printf("\n=====================================\n");
        printf("   DOUBLY LINKED LIST MENU\n");
        printf("=====================================\n");
        printf("1. Insert at front\n");
        printf("2. Insert at last\n");
        printf("3. Insert at any position\n");
        printf("4. Delete at front\n");
        printf("5. Delete at last\n");
        printf("6. Delete at any position\n");
        printf("7. Delete by value\n");
        printf("8. Display List\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter value to insert at front: ");
                scanf("%d", &val);
                insertFront(val);
                break;
            case 2:
                printf("Enter value to insert at last: ");
                scanf("%d", &val);
                insertLast(val);
                break;
            case 3:
                printf("Enter value: ");
                scanf("%d", &val);
                printf("Enter position (1-based index): ");
                scanf("%d", &pos);
                insertAtPosition(val, pos);
                break;
            case 4:
                deleteFront();
                break;
            case 5:
                deleteLast();
                break;
            case 6:
                printf("Enter position to delete (1-based index): ");
                scanf("%d", &pos);
                deleteAtPosition(pos);
                break;
            case 7:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                deleteByValue(val);
                break;
            case 8:
                display();
                break;
            case 9:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}