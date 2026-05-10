#include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[1000];

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int min_val = arr[0];
    int max_val = arr[0];
    int sum = 0;
    float average;

    // Parallel Reduction for Minimum
#pragma omp parallel for reduction(min:min_val)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < min_val)
        {
            min_val = arr[i];
        }
    }

    // Parallel Reduction for Maximum
#pragma omp parallel for reduction(max:max_val)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }

    // Parallel Reduction for Sum
#pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++)
    {
        sum = sum + arr[i];
    }

    // Average
    average = (float)sum / n;

    cout << "\nMinimum Value = " << min_val;
    cout << "\nMaximum Value = " << max_val;
    cout << "\nSum = " << sum;
    cout << "\nAverage = " << average << endl;

    return 0;
}
