#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *link;
};

struct list
{
    int count;
    struct node *head;
};

struct node *createNode(int val)
{
    struct node *newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newnode->data = val;
    newnode->link = NULL;
    return newnode;
}

void initialize(struct list *l)
{
    l->count = 0;
    l->head = NULL;
}

void display(struct list *l)
{
    struct node *current = l->head;

    if (current == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("List: ");
    while (current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->link;
    }
    printf("NULL\n");
}

void insertFront(struct list *l, int val)
{
    struct node *newnode = createNode(val);

    newnode->link = l->head;
    l->head = newnode;
    l->count++;
}

void insertRear(struct list *l, int val)
{
    struct node *newnode = createNode(val);
    struct node *current = l->head;

    if (l->head == NULL)
        l->head = newnode;
    else
    {
        while (current->link != NULL)
            current = current->link;

        current->link = newnode;
    }

    l->count++;
}

void deleteFront(struct list *l)
{
    struct node *temp;

    if (l->head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    temp = l->head;
    l->head = temp->link;
    printf("Deleted element: %d\n", temp->data);
    free(temp);
    l->count--;
}

void deleteRear(struct list *l)
{
    struct node *current = l->head;
    struct node *prev = NULL;

    if (l->head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while (current->link != NULL)
    {
        prev = current;
        current = current->link;
    }

    if (prev == NULL)
        l->head = NULL;
    else
        prev->link = NULL;

    printf("Deleted element: %d\n", current->data);
    free(current);
    l->count--;
}

void insertPosition(struct list *l, int pos, int val)
{
    struct node *current;
    struct node *newnode;
    int i;

    if (pos < 1 || pos > l->count + 1)
    {
        printf("Invalid position\n");
        return;
    }

    if (pos == 1)
    {
        insertFront(l, val);
        return;
    }

    newnode = createNode(val);
    current = l->head;

    for (i = 1; i < pos - 1; i++)
        current = current->link;

    newnode->link = current->link;
    current->link = newnode;
    l->count++;
}

void deletePosition(struct list *l, int pos)
{
    struct node *current = l->head;
    struct node *temp;
    int i;

    if (pos < 1 || pos > l->count)
    {
        printf("Invalid position\n");
        return;
    }

    if (pos == 1)
    {
        deleteFront(l);
        return;
    }

    for (i = 1; i < pos - 1; i++)
        current = current->link;

    temp = current->link;
    current->link = temp->link;

    printf("Deleted element: %d\n", temp->data);
    free(temp);
    l->count--;
}

int searchKey(struct list *l, int key)
{
    struct node *current = l->head;
    int pos = 1;

    while (current != NULL)
    {
        if (current->data == key)
            return pos;

        current = current->link;
        pos++;
    }

    return -1;
}

void deleteKey(struct list *l, int key)
{
    int pos = searchKey(l, key);

    if (pos == -1)
        printf("Key not found\n");
    else
        deletePosition(l, pos);
}

void insertOrdered(struct list *l, int val)
{
    struct node *newnode = createNode(val);
    struct node *current = l->head;

    if (l->head == NULL || l->head->data >= val)
    {
        newnode->link = l->head;
        l->head = newnode;
    }
    else
    {
        while (current->link != NULL &&
               current->link->data < val)
            current = current->link;

        newnode->link = current->link;
        current->link = newnode;
    }

    l->count++;
}

void createOrdered(struct list *l)
{
    int n, i, val;

    while (l->head != NULL)
        deleteFront(l);

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 0)
    {
        printf("Invalid number\n");
        return;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter element: ");
        scanf("%d", &val);
        insertOrdered(l, val);
    }

    printf("Ordered list created\n");
    display(l);
}

void reverseList(struct list *l)
{
    struct node *prev = NULL;
    struct node *current = l->head;
    struct node *next;

    while (current != NULL)
    {
        next = current->link;
        current->link = prev;
        prev = current;
        current = next;
    }

    l->head = prev;
    printf("List reversed\n");
    display(l);
}

void copyList(struct list *l)
{
    struct list copy;
    struct node *current = l->head;

    initialize(&copy);

    while (current != NULL)
    {
        insertRear(&copy, current->data);
        current = current->link;
    }

    printf("Copied list:\n");
    display(&copy);

    while (copy.head != NULL)
        deleteFront(&copy);
}

void freeList(struct list *l)
{
    while (l->head != NULL)
    {
        struct node *temp = l->head;
        l->head = l->head->link;
        free(temp);
    }

    l->count = 0;
}

int main()
{
    struct list l;
    int choice, val, pos, key;

    initialize(&l);

    printf("\n--- SINGLY LINKED LIST ---\n1. Insert at front\n2. Insert at rear\n3. Delete at front\n4. Delete at rear\n5. Insert at position\n6. Delete at position\n7. Delete by key\n8. Search by key\n9. Create ordered list\n10. Reverse list\n11. Copy list\n12. Exit\n");

    do
    {
         printf("\n Enter your choice: ");
         scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &val);
                insertFront(&l, val);
                display(&l); 
                break;

            case 2:
                printf("Enter element: ");
                scanf("%d", &val);
                insertRear(&l, val);
                display(&l);
                break;

            case 3:
                deleteFront(&l);
                display(&l);
                break;

            case 4:
                deleteRear(&l);
                display(&l);
                break;

            case 5:
                printf("Enter position and element: ");
                scanf("%d%d", &pos, &val);
                insertPosition(&l, pos, val);
                display(&l);
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deletePosition(&l, pos);
                display(&l);
                break;

            case 7:
                printf("Enter key: ");
                scanf("%d", &key);
                deleteKey(&l, key);
                display(&l);
                break;

            case 8:
                printf("Enter key: ");
                scanf("%d", &key);
                pos = searchKey(&l, key);

                if (pos == -1)
                    printf("Key not found\n");
                else
                    printf("Key found at position %d\n", pos);
                break;

            case 9:
                createOrdered(&l);
                break;

            case 10:
                reverseList(&l);
                break;

            case 11:
                copyList(&l);
                break;

            case 12:
                freeList(&l);
                printf("Program terminated\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 12);

    return 0;
}