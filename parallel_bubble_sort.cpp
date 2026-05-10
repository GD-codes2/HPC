#include <iostream>
#include <omp.h>
#include <iomanip>

using namespace std;

// Sequential Bubble Sort
void sequentialBubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Parallel Bubble Sort
void parallelBubbleSort(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
#pragma omp parallel for
        for (int j = i % 2; j < n - 1; j += 2)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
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

    int arr1[5000], arr2[5000];

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> arr1[i];
        arr2[i] = arr1[i];
    }

    // Sequential Timing
    double start1 = omp_get_wtime();

    sequentialBubbleSort(arr1, n);

    double end1 = omp_get_wtime();

    // Parallel Timing
    double start2 = omp_get_wtime();

    parallelBubbleSort(arr2, n);

    double end2 = omp_get_wtime();

    cout << fixed << setprecision(10);

    cout << "\nSequential Bubble Sort Result:\n";
    display(arr1, n);

    cout << "Sequential Execution Time: "
         << end1 - start1 << " seconds\n";

    cout << "\nParallel Bubble Sort Result:\n";
    display(arr2, n);

    cout << "Parallel Execution Time: "
         << end2 - start2 << " seconds\n";

    return 0;
}
