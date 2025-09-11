#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert at end
void insertEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void createLoop(struct Node* head) {
    if (head == NULL || head->next == NULL) return;
    struct Node* temp = head;
    struct Node* loopNode = head->next; 
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = loopNode; 
}

void detectAndRemoveLoop(struct Node* head) {
    struct Node *slow = head, *fast = head;
    int loopFound = 0;

    while (slow && fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {  
            loopFound = 1;
            break;
        }
    }

    if (loopFound) {
        slow = head;
        while (slow->next != fast->next) {
            slow = slow->next;
            fast = fast->next;
        }
        fast->next = NULL; // Remove loop
        printf("\nLoop detected and removed.\n");
    } else {
        printf("\nNo loop found.\n");
    }
}

// Remove duplicates from linked list
void removeDuplicates(struct Node* head) {
    struct Node* ptr1 = head;
    struct Node* ptr2;
    struct Node* dup;

    while (ptr1 != NULL && ptr1->next != NULL) {
        ptr2 = ptr1;
        while (ptr2->next != NULL) {
            if (ptr1->data == ptr2->next->data) {
                dup = ptr2->next;
                printf("Removing duplicate node with value: %d\n", dup->data);
                ptr2->next = ptr2->next->next;
                free(dup);
            } else {
                ptr2 = ptr2->next;
            }
        }
        ptr1 = ptr1->next;
    }
}

// Function to print linked list
void printList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;

    insertEnd(&head, 10);
    insertEnd(&head, 20);
    insertEnd(&head, 20);
    insertEnd(&head, 30);
    insertEnd(&head, 40);
    insertEnd(&head, 30);

    // Create loop for testing
    //createLoop(head);
    
    detectAndRemoveLoop(head);

    removeDuplicates(head);

    printf("\nLinked list after removing duplicates:\n");
    printList(head);

    return 0;
}
