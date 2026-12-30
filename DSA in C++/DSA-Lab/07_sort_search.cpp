#include <iostream>
#include <algorithm>
#include <vector>
#include <cassert>
using namespace std;
void bubble(int a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool changed = false;
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
                changed = true;
            }
        if (!changed)
            break;
    }
}
void selection(int a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int smallest = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[smallest])
                smallest = j;
        swap(a[i], a[smallest]);
    }
}
void insertion(int a[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}
void mergeSort(int a[], int l, int r)
{
    if (l >= r)
        return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    vector<int> temp;
    int i = l, j = m + 1;
    while (i <= m && j <= r)
    {
        if (a[i] <= a[j])
            temp.push_back(a[i++]);
        else
            temp.push_back(a[j++]);
    }
    while (i <= m)
        temp.push_back(a[i++]);
    while (j <= r)
        temp.push_back(a[j++]);
    for (int k = l; k <= r; k++)
        a[k] = temp[k - l];
}
void quickSort(int a[], int l, int r)
{
    if (l >= r)
        return;
    int pivot = a[r], p = l;
    for (int j = l; j < r; j++)
    {
        if (a[j] < pivot)
        {
            swap(a[p], a[j]);
            p++;
        }
    }
    swap(a[p], a[r]);
    quickSort(a, l, p - 1);
    quickSort(a, p + 1, r);
}
void heapify(int a[], int n, int i)
{
    int largest = i, left = 2 * i + 1, right = 2 * i + 2;
    if (left < n && a[left] > a[largest])
        largest = left;
    if (right < n && a[right] > a[largest])
        largest = right;
    if (largest != i)
    {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}
void heapSort(int a[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);
    for (int end = n - 1; end > 0; end--)
    {
        swap(a[0], a[end]);
        heapify(a, end, 0);
    }
}
int linearSearch(int a[], int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}
int binarySearch(int a[], int n, int key)
{
    int low = 0, high = n - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (a[mid] == key)
            return mid;
        if (a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}
int main()
{
    const char *names[] = {"Bubble", "Selection", "Insertion", "Merge", "Quick", "Heap"};
    for (int choice = 0; choice < 6; choice++)
    {
        int a[] = {5, 3, 8, 2, 1};
        int n = sizeof(a) / sizeof(a[0]);
        cout << names[choice] << " | index of 8 before " << linearSearch(a, n, 8) << " | ";
        switch (choice)
        {
        case 0:
            bubble(a, n);
            break;
        case 1:
            selection(a, n);
            break;
        case 2:
            insertion(a, n);
            break;
        case 3:
            mergeSort(a, 0, n - 1);
            break;
        case 4:
            quickSort(a, 0, n - 1);
            break;
        case 5:
            heapSort(a, n);
            break;
        }
        assert(is_sorted(a, a + n));
        for (int x : a)
            cout << x << " ";
        cout << "| index of 8 after " << binarySearch(a, n, 8) << "\n";
    }
}
