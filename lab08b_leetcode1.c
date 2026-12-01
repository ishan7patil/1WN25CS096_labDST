#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

void insertEnd(struct Node **head, int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    struct Node *temp = *head;

    newNode->data = value;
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

void display(struct Node *head)
{
    while (head != NULL)
    {
        printf("%d", head->data);
        if (head->next != NULL)
            printf(" <-> ");
        head = head->next;
    }
    printf("\n");
}

void minAdjacent(struct Node **head)
{
    struct Node *temp = *head;
    struct Node *newNode, *second;
    int sum, min;

    if (*head == NULL || (*head)->next == NULL)
    {
        printf("not enough nodes\n");
        return;
    }

    min = temp->data + temp->next->data;
    while (temp->next != NULL)
    {
        sum = temp->data + temp->next->data;
        if (sum < min)
            min = sum;
        temp = temp->next;
    }

    temp = *head;
    while (temp->next != NULL)
    {
        if (temp->data + temp->next->data == min)
            break;
        temp = temp->next;
    }

    second = temp->next;

    newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("memory allocation failed\n");
        return;
    }
    newNode->data = min;
    newNode->prev = temp->prev;
    newNode->next = second->next;

    if (temp->prev != NULL)
        temp->prev->next = newNode;
    else
        *head = newNode;

    if (second->next != NULL)
        second->next->prev = newNode;

    free(temp);
    free(second);

    printf("minimum adjacent sum: %d\n", min);
}

int main()
{
    struct Node *head = NULL;
    struct Node *temp;
    int n, i, value;

    printf("enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("enter value %d: ", i + 1);
        scanf("%d", &value);
        insertEnd(&head, value);
    }

    printf("\noriginal list: ");
    display(head);

    minAdjacent(&head);

    printf("updated list:  ");
    display(head);

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}

