#include <stdio.h>
#include <stdlib.h>

struct Node
{
    struct Node *prev;
    int data;
    struct Node *next;
};

void insertEnd(struct Node **head, int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *temp = *head;

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL)
    {
        newNode->prev = NULL;
        *head = newNode;
        return;
    }

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

void insertLeft(struct Node **head, int target, int value)
{
    struct Node *temp = *head;
    struct Node *newNode;

    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while (temp != NULL && temp->data != target)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("%d not found in the list\n", target);
        return;
    }

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->data = value;
    newNode->next = temp;
    newNode->prev = temp->prev;

    if (temp->prev != NULL)
        temp->prev->next = newNode;
    else
        *head = newNode;

    temp->prev = newNode;

    printf("%d inserted to the left of %d\n", value, target);
}

void deleteValue(struct Node **head, int value)
{
    struct Node *temp = *head;

    if (*head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while (temp != NULL && temp->data != value)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("%d not found in the list\n", value);
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        *head = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    printf("Deleted element: %d\n", temp->data);
    free(temp);
}

void display(struct Node *head)
{
    struct Node *curr = head;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("List: ");
    while (curr != NULL)
    {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

int main()
{
    struct Node *head = NULL;
    struct Node *temp;
    int choice, n, i, value, target;

    while (1)
    {
        printf("\n--- doubly linked list ---\n");
        printf("1. create list\n");
        printf("2. insert a node to the left of a node\n");
        printf("3. delete a node by value\n");
        printf("4. display\n");
        printf("5. exit\n");
        printf("enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("enter number of nodes: ");
            scanf("%d", &n);
            for (i = 0; i < n; i++)
            {
                printf("enter value %d: ", i + 1);
                scanf("%d", &value);
                insertEnd(&head, value);
            }
            break;

        case 2:
            printf("enter the value of the node to insert to the left of: ");
            scanf("%d", &target);
            printf("enter the new value: ");
            scanf("%d", &value);
            insertLeft(&head, target, value);
            break;

        case 3:
            printf("enter the value to delete: ");
            scanf("%d", &value);
            deleteValue(&head, value);
            break;

        case 4:
            display(head);
            break;

        case 5:
            while (head != NULL)
            {
                temp = head;
                head = head->next;
                free(temp);
            }
            return 0;

        default:
            printf("invalid choice\n");
        }
    }
}
