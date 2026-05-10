#include <iostream>
#include <omp.h>
#include <iomanip>

using namespace std;

// Merge Function
void merge(int arr[], int low, int mid, int high)
{
    int i, j, k;
    int n1 = mid - low + 1;
    int n2 = high - mid;

    int L[1000], R[1000];

    for (i = 0; i < n1; i++)
        L[i] = arr[low + i];

    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = low;

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Sequential Merge Sort
void sequentialMergeSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;

        sequentialMergeSort(arr, low, mid);
        sequentialMergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

// Parallel Merge Sort
void parallelMergeSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;

#pragma omp parallel sections
        {
#pragma omp section
            parallelMergeSort(arr, low, mid);

#pragma omp section
            parallelMergeSort(arr, mid + 1, high);
        }

        merge(arr, low, mid, high);
    }
}

// Display Function
void display(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr1[1000], arr2[1000];

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> arr1[i];
        arr2[i] = arr1[i];
    }

    // Sequential Timing
    double start1 = omp_get_wtime();

    sequentialMergeSort(arr1, 0, n - 1);

    double end1 = omp_get_wtime();

    // Parallel Timing
    double start2 = omp_get_wtime();

    parallelMergeSort(arr2, 0, n - 1);

    double end2 = omp_get_wtime();

    cout << fixed << setprecision(10);

    cout << "\nSequential Merge Sort Result:\n";
    display(arr1, n);

    cout << "Sequential Execution Time: "
         << end1 - start1 << " seconds\n";

    cout << "\nParallel Merge Sort Result:\n";
    display(arr2, n);

    cout << "Parallel Execution Time: "
         << end2 - start2 << " seconds\n";

    return 0;
}
