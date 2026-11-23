#include <stdio.h>

#define MAX 100

void displayArray(int arr[], int n)
{
    int i;
    if (n == 0)
    {
        printf("\nArray is empty.\n");
        return;
    }
    printf("\nArray: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

//copyArr bcoz sorting fun work on temparr not original array
void copyArray(int source[], int destination[], int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void insertElement(int arr[], int *n)
{
    int value;      //new element
    int position;      //where to insert
    int i;              //loop variable
    if (*n >= MAX)
    {
        printf("\nArray is full.\n");
        return;
    }
    printf("\nEnter element: ");
    scanf("%d", &value);

    printf("Enter position (1 to %d): ", *n + 1);
    scanf("%d", &position);

    if (position < 1 || position > *n + 1)
    {
        printf("Invalid position.\n");
        return;
    }

    for (i = *n; i >= position; i--)
    {
        arr[i] = arr[i - 1];
    }
    arr[position - 1] = value;
    (*n)++;     //increment no. of elements after adding an element
    printf("Element inserted successfully.\n");
}

void readElements(int arr[], int n)
{
    displayArray(arr, n);
}

void updateElement(int arr[], int n)
{
    int position;
    int value;

    if (n == 0)
    {
        printf("\nArray is empty.\n");
        return;
    }

    printf("\nEnter position to update (1 to %d): ", n);
    scanf("%d", &position);

    if (position < 1 || position > n)
    {
        printf("Invalid position.\n");
        return;
    }

    printf("Enter new value: ");
    scanf("%d", &value);

    arr[position - 1] = value;     //replaces the old value with the new value at the specified position

    printf("Element updated successfully.\n");
}

void deleteElement(int arr[], int *n)
{
    int position;
    int i;

    if (*n == 0)
    {
        printf("\nArray is empty.\n");
        return;
    }
    printf("\nEnter position to delete (1 to %d): ", *n);
    scanf("%d", &position);
    if (position < 1 || position > *n)
    {
        printf("Invalid position.\n");
        return;
    }

    for (i = position - 1; i < *n - 1; i++)    //starts from the element being deleted
    {
        arr[i] = arr[i + 1];   //moves every element one position left
    }

    (*n)--;

    printf("Element deleted successfully.\n");
}

//searching=> linear search
int linearSearch(int arr[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (arr[i] == key)    //checks whether the current element equals the search value
        {
            return i;
        }
    }
    return -1;       //-1 indicates element not found
}

//binary search
int binarySearch(int arr[], int n, int key)
{
    int low = 0;
    int high = n - 1;
    int mid;

    while (low <= high)
    {
        mid = (low + high) / 2;
        if (arr[mid] == key)
        {
            return mid;
        }
        else if (key < arr[mid])      //if key is smller search in the left half 
        {
            high = mid - 1;
        }
        else    //search in the right half
        {
            low = mid + 1;
        }
    }
    return -1;
}

//sorting=> bubble sort
void bubbleSort(int arr[], int n)
{
    int i, j;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

//insertion sort
void insertionSort(int arr[], int n)
{
    int i, j, key;
    for (i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n)
{
    int i, j;
    int minIndex;

    for (i = 0; i < n - 1; i++)
    {
        minIndex = i;

        for (j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }

        if (minIndex != i)
        {
            swap(&arr[i], &arr[minIndex]);
        }
    }
}

void merge(int arr[], int low, int mid, int high)
{
    int temp[MAX];    //temp array used during merging
    int i = low;      //i=> first half
    int j = mid + 1;     //j=>second half
    int k = low;       //k=>temp array

    while (i <= mid && j <= high)
    {
        if (arr[i] <= arr[j])
        {
            temp[k] = arr[i];    //smaller elements goes into temp arr
            i++;
        }

        else
        {
            temp[k] = arr[j];
            j++;
        }

        k++;
    }

    while (i <= mid)
    {
        temp[k] = arr[i];    //copy the remaining el from first half
        i++;
        k++;
    }

    while (j <= high)
    {
        temp[k] = arr[j];     //copy the rem el from second half too

        j++;
        k++;
    }

    for (i = low; i <= high; i++)
    {
        arr[i] = temp[i];
    }
}

void mergeSort(int arr[], int low, int high)
{
    int mid;

    if (low < high)
    {
        mid = (low + high) / 2;

        mergeSort(arr, low, mid);     //sorts left half

        mergeSort(arr, mid + 1, high);      //sorts right half

        merge(arr, low, mid, high);      //combines both sorted halves
    }
}

//partitions the array,put pivot in its right place and return pivot's final idx
int partition(int arr[], int low, int high)
{
    int pivot;
    int i;   //boundary of the smaller region
    int j;   //scans the array from low to high-1

    pivot = arr[high];        //last el is selected as pivot
    //also pivot is the element around which we partition
    i = low - 1;           //if low=0 then i=-1 boundary of the smaller region of pivot
    //starting from low going until high-1
    for (j = low; j < high; j++)   
    {
        if (arr[j] < pivot)         //if the curr el is smaller than the pivot
        {
            i++;   //increment the boundary of the smaller region
            swap(&arr[i], &arr[j]);   //swap the curr el with the first el of the larger region
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    int pivotIndex;

    if (low < high)
    {
        pivotIndex = partition(arr, low, high);

        quickSort(arr, low, pivotIndex - 1);

        quickSort(arr, pivotIndex + 1, high);
    }
}

int main()
{
    int arr[MAX];
    int tempArr[MAX];

    int n = 0;

    int choice;
    int key;
    int result;

    do
    {
        printf("\n----- CRUD OPERATIONS -----\n");
        printf("1. Create / Insert Element\n");
        printf("2. Read / Display Elements\n");
        printf("3. Update Element\n");
        printf("4. Delete Element\n");

        printf("\n----- SEARCHING -----\n");
        printf("5. Linear Search\n");
        printf("6. Binary Search\n");

        printf("\n----- SORTING -----\n");
        printf("7. Bubble Sort\n");
        printf("8. Insertion Sort\n");
        printf("9. Selection Sort\n");
        printf("10. Merge Sort\n");
        printf("11. Quick Sort\n");

        printf("\n12. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:

                insertElement(arr, &n);

                break;


            case 2:

                readElements(arr, n);

                break;


            case 3:

                updateElement(arr, n);

                break;


            case 4:

                deleteElement(arr, &n);

                break;

            case 5:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                printf("\nEnter element to search: ");
                scanf("%d", &key);

                result = linearSearch(arr, n, key);

                if (result != -1)
                {
                    printf("Element found at index %d.\n", result);
                    printf("Position = %d\n", result + 1);
                }

                else
                {
                    printf("Element not found.\n");
                }

                break;


            case 6:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                /*
                   Binary Search requires a sorted array.
                   So we make a copy and sort the copy.
                */

                copyArray(arr, tempArr, n);

                bubbleSort(tempArr, n);

                printf("\nSorted array: ");
                displayArray(tempArr, n);

                printf("Enter element to search: ");
                scanf("%d", &key);

                result = binarySearch(tempArr, n, key);

                if (result != -1)
                {
                    printf("Element found at index %d.\n", result);
                    printf("Position = %d\n", result + 1);
                }

                else
                {
                    printf("Element not found.\n");
                }

                break;

            case 7:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                copyArray(arr, tempArr, n);
                bubbleSort(tempArr, n);
                printf("\nAfter Bubble Sort:");
                displayArray(tempArr, n);
                break;

            case 8:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                copyArray(arr, tempArr, n);

                insertionSort(tempArr, n);

                printf("\nAfter Insertion Sort:");
                displayArray(tempArr, n);

                break;


            case 9:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                copyArray(arr, tempArr, n);

                selectionSort(tempArr, n);

                printf("\nAfter Selection Sort:");
                displayArray(tempArr, n);

                break;


            case 10:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                copyArray(arr, tempArr, n);

                mergeSort(tempArr, 0, n - 1);

                printf("\nAfter Merge Sort:");
                displayArray(tempArr, n);

                break;


            case 11:

                if (n == 0)
                {
                    printf("\nArray is empty.\n");
                    break;
                }

                copyArray(arr, tempArr, n);

                quickSort(tempArr, 0, n - 1);

                printf("\nAfter Quick Sort:");
                displayArray(tempArr, n);

                break;


            case 12:

                printf("\nProgram exited successfully.\n");

                break;


            default:

                printf("\nInvalid choice.\n");
        }

    } while (choice != 12);

    return 0;
}