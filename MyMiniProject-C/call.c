#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Call {
    int id;
    char name[50];
    char situation[100];
    int priority;
    struct Call* next;
};

struct Call* front = NULL;
int idCounter = 1;
int totalCalls = 0;

// Function to create a new call
struct Call* createCall(char name[], char situation[], int priority) {
    struct Call* newCall = (struct Call*)malloc(sizeof(struct Call));

    newCall->id = idCounter++;
    strcpy(newCall->name, name);
    strcpy(newCall->situation, situation);
    newCall->priority = priority;
    newCall->next = NULL;

    return newCall;
}

// Insert a call in priority queue
void addCall(char name[], char situation[], int priority) {
    struct Call* newCall = createCall(name, situation, priority);

    if (front == NULL || priority < front->priority) {
        newCall->next = front;
        front = newCall;
    } else {
        struct Call* temp = front;

        while (temp->next != NULL &&
               temp->next->priority <= priority) {
            temp = temp->next;
        }

        newCall->next = temp->next;
        temp->next = newCall;
    }

    totalCalls++;

    printf("\n>> Call Added Successfully!\n");
    printf("ID: %d\n", newCall->id);
    printf("Name: %s\n", newCall->name);
    printf("Priority: %d\n", newCall->priority);
    printf("Total Calls in Queue: %d\n", totalCalls);
}

// Attend highest priority call
void attendCall() {
    if (front == NULL) {
        printf("\n>> No calls to attend!\n");
        return;
    }

    struct Call* temp = front;

    printf("\n>> Attending Call\n");
    printf("ID: %d\n", temp->id);
    printf("Name: %s\n", temp->name);
    printf("Situation: %s\n", temp->situation);
    printf("Priority: %d\n", temp->priority);

    front = front->next;
    free(temp);

    totalCalls--;
    printf("Remaining Calls: %d\n", totalCalls);
}

// Display all calls
void displayCallCount() {
    printf("\nCurrent Calls in Queue: %d\n", totalCalls);

    if (front == NULL) {
        printf("No pending calls.\n");
        return;
    }

    struct Call* temp = front;

    printf("\nPending Calls:\n");

    while (temp != NULL) {
        printf("ID: %d | Name: %s | Priority: %d | Situation: %s\n",
               temp->id,
               temp->name,
               temp->priority,
               temp->situation);

        temp = temp->next;
    }
}

// Remove call by ID
void removeCall(int id) {
    if (front == NULL) {
        printf("\n>> No calls to remove!\n");
        return;
    }

    struct Call* temp = front;
    struct Call* prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n>> Call ID %d not found!\n", id);
        return;
    }

    if (prev == NULL)
        front = temp->next;
    else
        prev->next = temp->next;

    printf("\n>> Call Removed\n");
    printf("ID: %d\n", temp->id);
    printf("Name: %s\n", temp->name);

    free(temp);
    totalCalls--;
}

// Update call details
void updateCall(int id) {
    if (front == NULL) {
        printf("\n>> No calls to update!\n");
        return;
    }

    struct Call* temp = front;

    while (temp != NULL && temp->id != id) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n>> Call ID %d not found!\n", id);
        return;
    }

    char newName[50];
    char newSituation[100];
    int newPriority;

    printf("\nEnter New Caller Name: ");
    fgets(newName, sizeof(newName), stdin);
    newName[strcspn(newName, "\n")] = '\0';

    printf("Enter New Situation: ");
    fgets(newSituation, sizeof(newSituation), stdin);
    newSituation[strcspn(newSituation, "\n")] = '\0';

    printf("Enter New Priority (1=High, 2=Medium, 3=Low): ");
    scanf("%d", &newPriority);
    getchar();

    removeCall(id);
    addCall(newName, newSituation, newPriority);

    printf(">> Call Updated Successfully!\n");
}

// Free memory before exit
void freeAllCalls() {
    struct Call* temp;

    while (front != NULL) {
        temp = front;
        front = front->next;
        free(temp);
    }

    totalCalls = 0;
}

int main() {
    int choice, priority, id;
    char name[50];
    char situation[100];

    while (1) {
        printf("\n===== Emergency Call Center =====\n");
        printf("1. Add Call\n");
        printf("2. Attend Call\n");
        printf("3. Display Calls\n");
        printf("4. Remove Call\n");
        printf("5. Update Call\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {

        case 1:
            printf("Enter Caller Name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = '\0';

            printf("Describe the Situation: ");
            fgets(situation, sizeof(situation), stdin);
            situation[strcspn(situation, "\n")] = '\0';

            printf("Enter Priority (1=High, 2=Medium, 3=Low): ");
            scanf("%d", &priority);
            getchar();

            addCall(name, situation, priority);
            break;

        case 2:
            attendCall();
            break;

        case 3:
            displayCallCount();
            break;

        case 4:
            printf("Enter Call ID to Remove: ");
            scanf("%d", &id);
            getchar();

            removeCall(id);
            break;

        case 5:
            printf("Enter Call ID to Update: ");
            scanf("%d", &id);
            getchar();

            updateCall(id);
            break;

        case 6:
            printf("\nExiting Program...\n");
            freeAllCalls();
            return 0;

        default:
            printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}