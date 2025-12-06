#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRIVAL_PROB 0.3   // 30% chance of customer arrival each minute
#define SERVICE_MIN 2
#define SERVICE_MAX 5

// ------------------------ Queue Structures ------------------------

typedef struct Customer {
    int arrivalTime;
    int serviceTime;
    struct Customer* next;
} Customer;

typedef struct Queue {
    Customer* front;
    Customer* rear;
    int size;
} Queue;

void initQueue(Queue* q) {
    q->front = q->rear = NULL;
    q->size = 0;
}

int isEmpty(Queue* q) {
    return q->size == 0;
}

void enqueue(Queue* q, int arrivalTime) {
    Customer* newCustomer = (Customer*)malloc(sizeof(Customer));
    newCustomer->arrivalTime = arrivalTime;
    newCustomer->serviceTime = (rand() % (SERVICE_MAX - SERVICE_MIN + 1)) + SERVICE_MIN;
    newCustomer->next = NULL;

    if (isEmpty(q)) {
        q->front = q->rear = newCustomer;
    } else {
        q->rear->next = newCustomer;
        q->rear = newCustomer;
    }

    q->size++;
}

Customer* dequeue(Queue* q) {
    if (isEmpty(q)) return NULL;

    Customer* temp = q->front;
    q->front = q->front->next;

    if (q->front == NULL)
        q->rear = NULL;

    q->size--;
    return temp;
}

// ------------------------ Simulation ------------------------

int customerArrives() {
    return (rand() / (double)RAND_MAX) < ARRIVAL_PROB;
}

void runSimulation(int totalMinutes) {
    Queue q;
    initQueue(&q);

    Customer* current = NULL;
    int timeRemaining = 0;
    int customersServed = 0;
    int totalWaitTime = 0;

    for (int minute = 0; minute < totalMinutes; minute++) {
        // Customer arrival
        if (customerArrives()) {
            enqueue(&q, minute);
            printf("[Minute %d] New customer arrived.\n", minute);
        }

        // If teller is free, take next customer
        if (current == NULL && !isEmpty(&q)) {
            current = dequeue(&q);
            current->serviceTime;  // already assigned
            timeRemaining = current->serviceTime;

            int wait = minute - current->arrivalTime;
            totalWaitTime += wait;
            customersServed++;

            printf("[Minute %d] Started serving a customer (waited %d minutes).\n",
                   minute, wait);
        }

        // Process current customer
        if (current != NULL) {
            timeRemaining--;

            if (timeRemaining <= 0) {
                printf("[Minute %d] Finished serving a customer.\n", minute);
                free(current);
                current = NULL;
            }
        }
    }

    // Summary
    printf("\n===== Simulation Summary =====\n");
    printf("Total customers served: %d\n", customersServed);
    printf("Average wait time: %.2f minutes\n",
           customersServed == 0 ? 0 : (double)totalWaitTime / customersServed);
    printf("Customers still in queue: %d\n", q.size);

    // Free remaining customers
    while (!isEmpty(&q)) {
        Customer* leftover = dequeue(&q);
        free(leftover);
    }
}

// ------------------------ Main ------------------------

int main() {
    srand(time(NULL));

    int simTime;
    printf("Enter simulation time in minutes: ");
    scanf("%d", &simTime);

    runSimulation(simTime);

    return 0;
}
