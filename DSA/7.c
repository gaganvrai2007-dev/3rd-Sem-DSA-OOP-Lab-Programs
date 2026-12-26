#include <stdio.h>
#include <stdlib.h>

// Structure of a node
struct node
{
    int data;
    struct node *plink, *nlink;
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
    struct node *new;

    new = (struct node*)malloc(sizeof(struct node));

    if (new == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    new->data = val;
    new->plink = NULL;
    new->nlink = NULL;

    return new;
}

// Initialise the list
void initialise_list(struct list *dl)
{
    if (dl == NULL)
    {
        printf("List allocation failed!\n");
        exit(1);
    }

    dl->count = 0;

    dl->head = (struct node*)malloc(sizeof(struct node));

    if (dl->head == NULL)
    {
        printf("Header node allocation failed!\n");
        exit(1);
    }

    dl->head->nlink = NULL;
}

// Insert at start
void insertAtStart(struct list *dl, int val)
{
    struct node *new = createNode(val);
    struct node *current = dl->head->nlink;

    if (current == NULL)
    {
        dl->head->nlink = new;
        new->plink = new;
        new->nlink = new;

        dl->count++;
        return;
    }

    current->plink->nlink = new;
    new->nlink = current;
    new->plink = current->plink;
    current->plink = new;

    dl->head->nlink = new;
    dl->count++;
}

// Insert at end
void insertAtEnd(struct list *dl, int val)
{
    struct node *new = createNode(val);
    struct node *current = dl->head->nlink;

    if (current == NULL)
    {
        dl->head->nlink = new;
        new->plink = new;
        new->nlink = new;

        dl->count++;
        return;
    }

    current->plink->nlink = new;
    new->plink = current->plink;
    new->nlink = current;
    current->plink = new;

    dl->count++;
}

// Delete at start
void deleteAtStart(struct list *dl)
{
    struct node *current = dl->head->nlink;
    struct node *last;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    if (dl->count == 1)
    {
        dl->head->nlink = NULL;
    }
    else
    {
        last = current->plink;

        dl->head->nlink = current->nlink;
        current->nlink->plink = last;
        last->nlink = current->nlink;
    }

    free(current);
    dl->count--;

    printf("Deleted successfully.\n");
}

// Delete at end
void deleteAtEnd(struct list *dl)
{
    struct node *current = dl->head->nlink;
    struct node *last;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    last = current->plink;

    if (dl->count == 1)
    {
        dl->head->nlink = NULL;
    }
    else
    {
        last->plink->nlink = current;
        current->plink = last->plink;
    }

    free(last);
    dl->count--;

    printf("Deleted successfully.\n");
}

// Insert at specified position
void insertAtPosition(struct list *dl, int val, int pos)
{
    struct node *current;
    struct node *new;
    int i;

    if (pos < 1 || pos > dl->count + 1)
    {
        printf("Invalid position!\n");
        return;
    }

    if (pos == 1)
    {
        insertAtStart(dl, val);
        return;
    }

    if (pos == dl->count + 1)
    {
        insertAtEnd(dl, val);
        return;
    }

    current = dl->head->nlink;

    for (i = 1; i < pos; i++)
        current = current->nlink;

    new = createNode(val);

    new->nlink = current;
    new->plink = current->plink;

    current->plink->nlink = new;
    current->plink = new;

    dl->count++;

    printf("Inserted successfully.\n");
}

// Delete at specified position
void deleteAtPosition(struct list *dl, int pos)
{
    struct node *current;
    int i;

    if (pos < 1 || pos > dl->count)
    {
        printf("Invalid position!\n");
        return;
    }

    if (pos == 1)
    {
        deleteAtStart(dl);
        return;
    }

    if (pos == dl->count)
    {
        deleteAtEnd(dl);
        return;
    }

    current = dl->head->nlink;

    for (i = 1; i < pos; i++)
        current = current->nlink;

    current->plink->nlink = current->nlink;
    current->nlink->plink = current->plink;

    free(current);
    dl->count--;

    printf("Deleted successfully.\n");
}

// Delete by key
void deleteByKey(struct list *dl, int key)
{
    struct node *current = dl->head->nlink;
    int i;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    for (i = 0; i < dl->count; i++)
    {
        if (current->data == key)
        {
            if (dl->count == 1)
            {
                dl->head->nlink = NULL;
            }
            else
            {
                current->plink->nlink = current->nlink;
                current->nlink->plink = current->plink;

                if (current == dl->head->nlink)
                    dl->head->nlink = current->nlink;
            }

            free(current);
            dl->count--;

            printf("Key deleted successfully.\n");
            return;
        }

        current = current->nlink;
    }

    printf("Key not found!\n");
}

// Search by key
void searchByKey(struct list *dl, int key)
{
    struct node *current = dl->head->nlink;
    int pos = 1;

    while (current != NULL && pos <= dl->count)
    {
        if (current->data == key)
        {
            printf("Key found at position %d.\n", pos);
            return;
        }

        current = current->nlink;
        pos++;
    }

    printf("Key not found!\n");
}

// Create an ordered list
void createOrderedList(struct list *dl, int val)
{
    struct node *new = createNode(val);
    struct node *current = dl->head->nlink;
    int i = 0;

    if (current == NULL)
    {
        dl->head->nlink = new;
        new->plink = new;
        new->nlink = new;

        dl->count++;
        return;
    }

    while (i < dl->count && current->data <= val)
    {
        current = current->nlink;
        i++;
    }

    new->nlink = current;
    new->plink = current->plink;

    current->plink->nlink = new;
    current->plink = new;

    if (i == 0)
        dl->head->nlink = new;

    dl->count++;
}

// Reverse the list
void reverseList(struct list *dl)
{
    struct node *current;
    struct node *temp;
    struct node *last;
    int i;

    if (dl->count <= 1)
    {
        printf("List cannot be reversed further.\n");
        return;
    }

    current = dl->head->nlink;
    last = current->plink;

    for (i = 0; i < dl->count; i++)
    {
        temp = current->nlink;
        current->nlink = current->plink;
        current->plink = temp;

        current = temp;
    }

    dl->head->nlink = last;

    printf("List reversed successfully.\n");
}

// Create a copy of the list
struct list* copyList(struct list *dl)
{
    struct list *newList;
    struct node *current;
    int i;

    newList = (struct list*)malloc(sizeof(struct list));

    if (newList == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    initialise_list(newList);

    current = dl->head->nlink;

    for (i = 0; i < dl->count; i++)
    {
        insertAtEnd(newList, current->data);
        current = current->nlink;
    }

    return newList;
}

// Display the list
void display(struct list *dl)
{
    struct node *current = dl->head->nlink;
    int i;

    if (current == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    printf("Circular Doubly Linked List: ");

    for (i = 0; i < dl->count; i++)
    {
        printf("%d <-> ", current->data);
        current = current->nlink;
    }

    printf("(Back to first node)\n");
}

// Free the list
void freeList(struct list *dl)
{
    struct node *current;
    struct node *next;
    int i;

    current = dl->head->nlink;

    for (i = 0; i < dl->count; i++)
    {
        next = current->nlink;
        free(current);
        current = next;
    }

    free(dl->head);
    free(dl);
}

// Main function
int main()
{
    struct list *dl;
    struct list *copy;

    int choice, val, pos, key, n, i;

    dl = (struct list*)malloc(sizeof(struct list));

    if (dl == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    initialise_list(dl);

    printf("\n--- CIRCULAR DOUBLY LINKED LIST ---\n");

    printf("1. Insert at Start\n");
    printf("2. Insert at End\n");
    printf("3. Delete at Start\n");
    printf("4. Delete at End\n");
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
                insertAtStart(dl, val);
                display(dl);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insertAtEnd(dl, val);
                display(dl);
                break;

            case 3:
                deleteAtStart(dl);
                display(dl);
                break;

            case 4:
                deleteAtEnd(dl);
                display(dl);
                break;

            case 5:
                printf("Enter value: ");
                scanf("%d", &val);
                printf("Enter position: ");
                scanf("%d", &pos);
                insertAtPosition(dl, val, pos);
                display(dl);
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteAtPosition(dl, pos);
                display(dl);
                break;

            case 7:
                printf("Enter key: ");
                scanf("%d", &key);
                deleteByKey(dl, key);
                display(dl);
                break;

            case 8:
                printf("Enter key: ");
                scanf("%d", &key);
                searchByKey(dl, key);
                break;

            case 9:
                while (dl->count > 0)
                    deleteAtStart(dl);

                printf("Enter number of elements: ");
                scanf("%d", &n);

                for (i = 0; i < n; i++)
                {
                    printf("Enter value: ");
                    scanf("%d", &val);
                    createOrderedList(dl, val);
                }

                printf("Ordered list created.\n");
                display(dl);
                break;

            case 10:
                reverseList(dl);
                display(dl);
                break;

            case 11:
                copy = copyList(dl);
                printf("Copied list:\n");
                display(copy);
                freeList(copy);
                break;

            case 12:
                freeList(dl);
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 12);

    return 0;
}
