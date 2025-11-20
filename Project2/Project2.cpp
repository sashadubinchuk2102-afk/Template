#include <iostream>
#include "Array.h"
using namespace std;

int main()
{
    Array<int> arr(3, 2);

    arr.Add(10);
    arr.Add(20);
    arr.Add(30);
    arr.Add(40);

    cout << "Size: " << arr.GetSize() << endl;
    cout << "UpperBound: " << arr.GetUpperBound() << endl;

    arr.InsertAt(1, 99);
    arr.RemoveAt(0);

    for (int i = 0; i <= arr.GetUpperBound(); i++)
        cout << arr[i] << " ";

    cout << endl;

}
