#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void display(int *arr, int size)
{
    printf("Array: ");
    for (int i = 0; i < size; i++)
        printf("%d ", *(arr + i));

    printf("\n");
}

void insertAtPosition(int *arr, int *size, int pos, int ele)
{
    if (*size == MAX || pos < 1 || pos > *size + 1) {
        printf("Invalid position or array full\n");
        return;
    }

    for (int i = *size; i >= pos; i--)
        *(arr + i) = *(arr + i - 1);

    *(arr + pos - 1) = ele;
    (*size)++;

    display(arr, *size);
}

void deleteAtPosition(int *arr, int *size, int pos)
{
    if (pos < 1 || pos > *size) {
        printf("Invalid position\n");
        return;
    }

    printf("Deleted element: %d\n", *(arr + pos - 1));

    for (int i = pos - 1; i < *size - 1; i++)
        *(arr + i) = *(arr + i + 1);

    (*size)--;

    display(arr, *size);
}

void insertByKey(int *arr, int *size, int key, int ele)
{
    if (*size == MAX) {
        printf("Array is full\n");
        return;
    }

    int pos = searchElement(arr, *size, key);

    if (pos == -1) {
        printf("Key not found\n");
        return;
    }

    insertAtPosition(arr, size, pos + 2, ele);
}

void deleteByKey(int *arr, int *size, int key)
{
    int pos;

    pos = searchElement(arr, *size, key);

    if (pos == -1) {
        printf("Key not found\n");
        return;
    }

    deleteAtPosition(arr, size, pos + 1);
}

void insertByOrder(int *arr, int *size, int ele)
{
    if (*size == MAX) {
        printf("Array is full\n");
        return;
    }

    int i = *size - 1;

    while (i >= 0 && *(arr + i) > ele) {
        *(arr + i + 1) = *(arr + i);
        i--;
    }

    *(arr + i + 1) = ele;
    (*size)++;

    display(arr, *size);
}

int searchElement(int *arr, int size, int key)
{
    for (int i = 0; i < size; i++) {
        if (*(arr + i) == key) {
            printf("Key found at index %d\n", i);
            return i;
        }
    }

    return -1;
}

void searchByPosition(int *arr, int size, int pos)
{
    if (pos < 1 || pos > size)
        printf("Invalid position\n");
    else
        printf("Element = %d\n", *(arr + pos - 1));
}

void reverseArray(int *arr, int size)
{
    for (int i = 0; i < size / 2; i++) {
       int temp = *(arr + i);
        *(arr + i) = *(arr + size - 1 - i);
        *(arr + size - 1 - i) = temp;
    }
}

int main()
{
    int staticArr[MAX];
    int *arr;
    int size, i, ch, pos, key, ele, mode;

    printf("1. Static allocation\n");
    printf("2. Dynamic allocation\n");
    printf("Enter choice: ");
    scanf("%d", &mode);

    if (mode == 1)
        arr = staticArr;
    else if (mode == 2) {
        arr = malloc(MAX * sizeof(int));

        if (arr == NULL) {
            printf("Memory allocation failed\n");
            return 1;
        }
    }
    else {
        printf("Invalid choice\n");
        return 1;
    }

    printf("Enter number of elements: ");
    scanf("%d", &size);

    if (size < 0 || size > MAX) {
        printf("Invalid size\n");
        if (mode == 2)
            free(arr);
        return 1;
    }

    printf("Enter array elements:\n");
    for (i = 0; i < size; i++)
        scanf("%d", arr + i);

        printf("\n--- ARRAY MENU ---\n1. Insert by position\n2. Delete by position\n3. Insert by key\n4. Delete by key\n5. Insert by order\n6. Search by key\n7. Search by position\n8. Reverse array\n9. Exit\n");

    do {
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            printf("Enter position and element: ");
            scanf("%d%d", &pos, &ele);
            insertAtPosition(arr, &size, pos, ele);
            break;

        case 2:
            printf("Enter position: ");
            scanf("%d", &pos);
            deleteAtPosition(arr, &size, pos);
            break;

        case 3:
            printf("Enter key and element: ");
            scanf("%d%d", &key, &ele);
            insertByKey(arr, &size, key, ele);
            break;

        case 4:
            printf("Enter key: ");
            scanf("%d", &key);
            deleteByKey(arr, &size, key);
            break;

        case 5:
            printf("Enter element: ");
            scanf("%d", &ele);
            insertByOrder(arr, &size, ele);
            break;

        case 6:
            printf("Enter key: ");
            scanf("%d", &key);
            if (searchElement(arr, size, key) == -1)
                printf("Key not found\n");
            break;

        case 7:
            printf("Enter position: ");
            scanf("%d", &pos);
            searchByPosition(arr, size, pos);
            break;

        case 8:
            printf("\nReversed ");
            reverseArray(arr, size);
            display(arr, size);
            break;

    
        case 9:
            printf("Exiting program\n");
            break;

        default:
            printf("Invalid choice\n");
        }

    } while (ch != 9);

    if (mode == 2)
        free(arr);

    return 0;
}