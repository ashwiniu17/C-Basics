/*Develop a menu driven program to implement ordinary Queue with 
static and dynamic memory allocation mechanisms. (Represent Queue 
using structure)*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

/* ---------- Queue using STATIC memory allocation (array) ---------- */
struct StaticQueue
{
    int items[MAX];
    int front;
    int rear;
};

/* ---------- Queue using DYNAMIC memory allocation (linked nodes) ---------- */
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

/* Read an integer safely from the keyboard. Returns 1 on success. */
int readInt(int *value)
{
    char line[50];
    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;
    return (sscanf(line, "%d", value) == 1);
}

/* ================= Static queue operations ================= */

void initStatic(struct StaticQueue *q)
{
    q->front = 0;
    q->rear = -1;
}

void enqueueStatic(struct StaticQueue *q, int item)
{
    if (q->rear == MAX - 1)
    {
        printf("Static Queue Overflow! Cannot insert %d.\n", item);
        return;
    }
    q->items[++(q->rear)] = item;
    printf("%d inserted into the static queue.\n", item);
}

void dequeueStatic(struct StaticQueue *q)
{
    if (q->front > q->rear)
    {
        printf("Static Queue Underflow! Queue is empty.\n");
        return;
    }
    printf("Deleted element: %d\n", q->items[q->front++]);

    if (q->front > q->rear)         /* queue became empty: reset it */
    {
        q->front = 0;
        q->rear = -1;
    }
}

void displayStatic(struct StaticQueue *q)
{
    int i;
    if (q->front > q->rear)
    {
        printf("Static Queue is empty.\n");
        return;
    }
    printf("Static Queue (front to rear): ");
    for (i = q->front; i <= q->rear; i++)
        printf("%d ", q->items[i]);
    printf("\n");
}

/* ================= Dynamic queue operations ================= */

void initDynamic(struct DynamicQueue *q)
{
    q->front = NULL;
    q->rear = NULL;
}

void enqueueDynamic(struct DynamicQueue *q, int item)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed! Cannot insert %d.\n", item);
        return;
    }
    newNode->data = item;
    newNode->next = NULL;

    if (q->rear == NULL)            /* first node */
        q->front = q->rear = newNode;
    else
    {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    printf("%d inserted into the dynamic queue.\n", item);
}

void dequeueDynamic(struct DynamicQueue *q)
{
    struct Node *temp;
    if (q->front == NULL)
    {
        printf("Dynamic Queue Underflow! Queue is empty.\n");
        return;
    }
    temp = q->front;
    printf("Deleted element: %d\n", temp->data);
    q->front = q->front->next;
    if (q->front == NULL)           /* queue became empty */
        q->rear = NULL;
    free(temp);
}

void displayDynamic(struct DynamicQueue *q)
{
    struct Node *p;
    if (q->front == NULL)
    {
        printf("Dynamic Queue is empty.\n");
        return;
    }
    printf("Dynamic Queue (front to rear): ");
    for (p = q->front; p != NULL; p = p->next)
        printf("%d ", p->data);
    printf("\n");
}

void freeDynamic(struct DynamicQueue *q)
{
    struct Node *temp;
    while (q->front != NULL)
    {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    q->rear = NULL;
}

/* ================= Menus ================= */

void staticMenu(struct StaticQueue *q)
{
    int choice, item;
    do
    {
        printf("\n--- STATIC QUEUE (size %d) ---\n", MAX);
        printf("1. Insert\n2. Delete\n3. Display\n4. Back to main menu\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
            choice = 0;
        switch (choice)
        {
            case 1:
                printf("Enter the element to insert: ");
                if (readInt(&item))
                    enqueueStatic(q, item);
                else
                    printf("Invalid input.\n");
                break;
            case 2: dequeueStatic(q); break;
            case 3: displayStatic(q); break;
            case 4: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
}

void dynamicMenu(struct DynamicQueue *q)
{
    int choice, item;
    do
    {
        printf("\n--- DYNAMIC QUEUE ---\n");
        printf("1. Insert\n2. Delete\n3. Display\n4. Back to main menu\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
            choice = 0;
        switch (choice)
        {
            case 1:
                printf("Enter the element to insert: ");
                if (readInt(&item))
                    enqueueDynamic(q, item);
                else
                    printf("Invalid input.\n");
                break;
            case 2: dequeueDynamic(q); break;
            case 3: displayDynamic(q); break;
            case 4: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
}

int main(void)
{
    struct StaticQueue sq;
    struct DynamicQueue dq;
    int choice;

    initStatic(&sq);
    initDynamic(&dq);

    do
    {
        printf("\n===== ORDINARY QUEUE =====\n");
        printf("1. Static memory allocation (array)\n");
        printf("2. Dynamic memory allocation (linked list)\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
            choice = 0;
        switch (choice)
        {
            case 1: staticMenu(&sq); break;
            case 2: dynamicMenu(&dq); break;
            case 3: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);

    freeDynamic(&dq);
    return 0;
}
