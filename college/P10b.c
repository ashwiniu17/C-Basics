/*Develop a menu driven program to implement Circular Queue with 
static and dynamic memory allocation mechanisms.(Represent Queue 
using structure) */


#include <stdio.h>
#include <stdlib.h>

#define MAX 5

/* Static Circular Queue */

struct StaticQueue
{
    int items[MAX];
    int front;
    int rear;
};

/* Dynamic Circular Queue */

struct Node
{
    int data;
    struct Node *next;
};

struct DynamicQueue
{
    struct Node *front;
    struct Node *rear;
};

/* Initialize static queue */

void initStatic(struct StaticQueue *q)
{
    q->front = -1;
    q->rear = -1;
}

/* Insert into static circular queue */

void enqueueStatic(struct StaticQueue *q, int item)
{
    if((q->rear + 1) % MAX == q->front)
    {
        printf("Circular Queue Overflow!\n");
        return;
    }

    if(q->front == -1)
        q->front = 0;

    q->rear = (q->rear + 1) % MAX;

    q->items[q->rear] = item;

    printf("%d inserted successfully.\n", item);
}

/* Delete from static circular queue */

void dequeueStatic(struct StaticQueue *q)
{
    int item;

    if(q->front == -1)
    {
        printf("Circular Queue Underflow!\n");
        return;
    }

    item = q->items[q->front];

    printf("Deleted element: %d\n", item);

    if(q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->front = (q->front + 1) % MAX;
    }
}

/* Display static circular queue */

void displayStatic(struct StaticQueue *q)
{
    int i;

    if(q->front == -1)
    {
        printf("Queue is empty.\n");
        return;
    }

    printf("Static Circular Queue: ");

    i = q->front;

    while(1)
    {
        printf("%d ", q->items[i]);

        if(i == q->rear)
            break;

        i = (i + 1) % MAX;
    }

    printf("\n");
}

/* Initialize dynamic queue */

void initDynamic(struct DynamicQueue *q)
{
    q->front = NULL;
    q->rear = NULL;
}

/* Insert into dynamic circular queue */

void enqueueDynamic(struct DynamicQueue *q, int item)
{
    struct Node *newNode;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if(newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = item;

    if(q->front == NULL)
    {
        q->front = newNode;
        q->rear = newNode;
        newNode->next = newNode;
    }
    else
    {
        newNode->next = q->front;
        q->rear->next = newNode;
        q->rear = newNode;
    }

    printf("%d inserted successfully.\n", item);
}

/* Delete from dynamic circular queue */

void dequeueDynamic(struct DynamicQueue *q)
{
    struct Node *temp;

    if(q->front == NULL)
    {
        printf("Dynamic Queue Underflow!\n");
        return;
    }

    temp = q->front;

    printf("Deleted element: %d\n", temp->data);

    if(q->front == q->rear)
    {
        q->front = NULL;
        q->rear = NULL;
    }
    else
    {
        q->front = q->front->next;
        q->rear->next = q->front;
    }

    free(temp);
}

/* Display dynamic circular queue */

void displayDynamic(struct DynamicQueue *q)
{
    struct Node *p;

    if(q->front == NULL)
    {
        printf("Dynamic Queue is empty.\n");
        return;
    }

    printf("Dynamic Circular Queue: ");

    p = q->front;

    do
    {
        printf("%d ", p->data);
        p = p->next;
    }
    while(p != q->front);

    printf("\n");
}

/* Free dynamic queue memory */

void freeDynamic(struct DynamicQueue *q)
{
    while(q->front != NULL)
        dequeueDynamic(q);
}

/* Static queue menu */

void staticMenu(struct StaticQueue *q)
{
    int choice, item;

    do
    {
        printf("\n--- STATIC CIRCULAR QUEUE ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Back to main menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &item);
                enqueueStatic(q, item);
                break;

            case 2:
                dequeueStatic(q);
                break;

            case 3:
                displayStatic(q);
                break;

            case 4:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 4);
}

/* Dynamic queue menu */

void dynamicMenu(struct DynamicQueue *q)
{
    int choice, item;

    do
    {
        printf("\n--- DYNAMIC CIRCULAR QUEUE ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Back to main menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &item);
                enqueueDynamic(q, item);
                break;

            case 2:
                dequeueDynamic(q);
                break;

            case 3:
                displayDynamic(q);
                break;

            case 4:
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 4);
}

/* Main function */

int main()
{
    struct StaticQueue sq;
    struct DynamicQueue dq;

    int choice;

    initStatic(&sq);
    initDynamic(&dq);

    do
    {
        printf("\n===== CIRCULAR QUEUE =====\n");
        printf("1. Static Memory Allocation\n");
        printf("2. Dynamic Memory Allocation\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                staticMenu(&sq);
                break;

            case 2:
                dynamicMenu(&dq);
                break;

            case 3:
                printf("Exiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while(choice != 3);

    freeDynamic(&dq);

    return 0;
}
