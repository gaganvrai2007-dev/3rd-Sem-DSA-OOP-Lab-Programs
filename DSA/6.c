#include <stdio.h>
#include <stdlib.h>

// Structure of a node
struct node
{
    int data;
    struct node *link;
};

// Structure of a list
struct list
{
    int count;
    struct node *head;
};

// Create a new node
struct node* createNode(int val)
{
    struct node *newNode;

    newNode = (struct node*)malloc(sizeof(struct node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = val;
    newNode->link = NULL;

    return newNode;
}

// Initialise the list
void initialise_list(struct list *cl)
{
    if (cl == NULL)
    {
        printf("List allocation failed!\n");
        exit(1);
    }

    cl->count = 0;

    cl->head = (struct node*)malloc(sizeof(struct node));

    if (cl->head == NULL)
    {
        printf("Header node allocation failed!\n");
        exit(1);
    }

    cl->head->link = NULL;
}

// Insert at front
void insertFront(struct list *cl, int val)
{
    struct node *newNode = createNode(val);
    struct node *current = cl->head->link;

    if (current == NULL)
    {
        newNode->link = newNode;
    }
    else
    {
        while (current->link != cl->head->link)
            current = current->link;

        newNode->link = cl->head->link;
        current->link = newNode;
    }

    cl->head->link = newNode;
    cl->count++;

    printf("Inserted successfully.\n");
}

// Insert at rear
void insertRear(struct list *cl, int val)
{
    struct node *newNode = createNode(val);
    struct node *current = cl->head->link;

    if (current == NULL)
    {
        newNode->link = newNode;
        cl->head->link = newNode;
    }
    else
    {
        while (current->link != cl->head->link)
            current = current->link;

        current->link = newNode;
        newNode->link = cl->head->link;
    }

    cl->count++;

    printf("Inserted successfully.\n");
}

// Delete at front
void deleteFront(struct list *cl)
{
    struct node *current = cl->head->link;
    struct node *last;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    if (current->link == current)
    {
        cl->head->link = NULL;
    }
    else
    {
        last = current;

        while (last->link != current)
            last = last->link;

        cl->head->link = current->link;
        last->link = cl->head->link;
    }

    free(current);
    cl->count--;

    printf("Deleted successfully.\n");
}

// Delete at rear
void deleteRear(struct list *cl)
{
    struct node *current = cl->head->link;
    struct node *prev = NULL;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    if (current->link == current)
    {
        cl->head->link = NULL;
    }
    else
    {
        while (current->link != cl->head->link)
        {
            prev = current;
            current = current->link;
        }

        prev->link = cl->head->link;
    }

    free(current);
    cl->count--;

    printf("Deleted successfully.\n");
}

// Insert at specified position
void insertAtPosition(struct list *cl, int val, int pos)
{
    struct node *current;
    struct node *newNode;
    int i;

    if (pos < 1 || pos > cl->count + 1)
    {
        printf("Invalid position!\n");
        return;
    }

    if (pos == 1)
    {
        insertFront(cl, val);
        return;
    }

    current = cl->head->link;

    for (i = 1; i < pos - 1; i++)
        current = current->link;

    newNode = createNode(val);

    newNode->link = current->link;
    current->link = newNode;

    cl->count++;

    printf("Inserted successfully.\n");
}

// Delete at specified position
void deleteAtPosition(struct list *cl, int pos)
{
    struct node *current;
    struct node *prev;
    int i;

    if (pos < 1 || pos > cl->count)
    {
        printf("Invalid position!\n");
        return;
    }

    if (pos == 1)
    {
        deleteFront(cl);
        return;
    }

    current = cl->head->link;
    prev = NULL;

    for (i = 1; i < pos; i++)
    {
        prev = current;
        current = current->link;
    }

    prev->link = current->link;

    free(current);
    cl->count--;

    printf("Deleted successfully.\n");
}

// Delete by key
void deleteByKey(struct list *cl, int key)
{
    struct node *current = cl->head->link;
    struct node *prev = NULL;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    do
    {
        if (current->data == key)
        {
            if (prev == NULL)
            {
                deleteFront(cl);
            }
            else
            {
                prev->link = current->link;
                free(current);
                cl->count--;

                printf("Key deleted successfully.\n");
            }

            return;
        }

        prev = current;
        current = current->link;

    } while (current != cl->head->link);

    printf("Key not found!\n");
}

// Search by key
void searchByKey(struct list *cl, int key)
{
    struct node *current = cl->head->link;
    int pos = 1;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    do
    {
        if (current->data == key)
        {
            printf("Key found at position %d.\n", pos);
            return;
        }

        current = current->link;
        pos++;

    } while (current != cl->head->link);

    printf("Key not found!\n");
}

// Insert elements in ascending order
void createOrderedList(struct list *cl, int val)
{
    struct node *newNode = createNode(val);
    struct node *current = cl->head->link;
    struct node *last;

    if (current == NULL)
    {
        newNode->link = newNode;
        cl->head->link = newNode;
        cl->count++;
        return;
    }

    if (val < current->data)
    {
        last = current;

        while (last->link != current)
            last = last->link;

        newNode->link = current;
        last->link = newNode;
        cl->head->link = newNode;

        cl->count++;
        return;
    }

    while (current->link != cl->head->link &&
           current->link->data <= val)
    {
        current = current->link;
    }

    newNode->link = current->link;
    current->link = newNode;

    cl->count++;
}

// Reverse the list
void reverseList(struct list *cl)
{
    struct node *current = cl->head->link;
    struct node *prev;
    struct node *next;
    struct node *last;
    int i;

    if (cl->count <= 1)
    {
        printf("List cannot be reversed further.\n");
        return;
    }

    last = current;

    while (last->link != current)
        last = last->link;

    prev = last;

    for (i = 0; i < cl->count; i++)
    {
        next = current->link;
        current->link = prev;
        prev = current;
        current = next;
    }

    cl->head->link = prev;

    printf("List reversed successfully.\n");
}

// Create a copy of the list
struct list* copyList(struct list *cl)
{
    struct list *newList;
    struct node *current;

    newList = (struct list*)malloc(sizeof(struct list));

    if (newList == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    initialise_list(newList);

    current = cl->head->link;

    if (current == NULL)
        return newList;

    do
    {
        insertRear(newList, current->data);
        current = current->link;

    } while (current != cl->head->link);

    return newList;
}

// Display the list
void display(struct list *cl)
{
    struct node *current = cl->head->link;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    printf("Circular Linked List: ");

    do
    {
        printf("%d -> ", current->data);
        current = current->link;

    } while (current != cl->head->link);

    printf("(Back to first node)\n");
    printf("Total nodes = %d\n", cl->count);
}

// Free the list
void freeList(struct list *cl)
{
    struct node *current = cl->head->link;
    struct node *next;
    int i;

    for (i = 0; i < cl->count; i++)
    {
        next = current->link;
        free(current);
        current = next;
    }

    free(cl->head);
    free(cl);
}

// Main function
int main()
{
    struct list *cl;
    struct list *copy;

    int choice, val, pos, key, n, i;

    cl = (struct list*)malloc(sizeof(struct list));

    if (cl == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    initialise_list(cl);
    printf("\n--- CIRCULAR SINGLY LINKED LIST ---\n");

        printf("1. Insert at Front\n");
        printf("2. Insert at Rear\n");
        printf("3. Delete at Front\n");
        printf("4. Delete at Rear\n");
        printf("5. Insert at Position\n");
        printf("6. Delete at Position\n");
        printf("7. Delete by Key\n");
        printf("8. Search by Key\n");
        printf("9. Create Ordered List\n");
        printf("10. Reverse List\n");
        printf("11. Copy List\n");
        printf("12. Exit\n");

    do
    {
  
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insertFront(cl, val);
                display(cl);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertRear(cl, val);
                display(cl);
                break;

            case 3:
                deleteFront(cl);
                display(cl);
                break;

            case 4:
                deleteRear(cl);
                display(cl);
                break;

            case 5:
                printf("Enter value: ");
                scanf("%d", &val);
                printf("Enter position: ");
                scanf("%d", &pos);
                insertAtPosition(cl, val, pos);
                display(cl);
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteAtPosition(cl, pos);
                display(cl);
                break;

            case 7:
                printf("Enter key: ");
                scanf("%d", &key);
                deleteByKey(cl, key);
                display(cl);
                break;

            case 8:
                printf("Enter key: ");
                scanf("%d", &key);
                searchByKey(cl, key);
                break;

            case 9:
                while (cl->count > 0)
                    deleteFront(cl);

                printf("Enter number of elements: ");
                scanf("%d", &n);

                for (i = 0; i < n; i++)
                {
                    printf("Enter value: ");
                    scanf("%d", &val);
                    createOrderedList(cl, val);
                }

                printf("Ordered list created.\n");
                display(cl);
                break;

            case 10:
                reverseList(cl);
                display(cl);
                break;

            case 11:
                copy = copyList(cl);
                printf("Copied list:\n");
                display(copy);
                freeList(copy);
                break;

            case 12:
                freeList(cl);
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }while (choice != 12);

    return 0;
}