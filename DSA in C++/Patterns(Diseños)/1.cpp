// I poured my heart into writing this code! If it helps you even a little, please consider leaving a star on GitHub—your support truly means the world to me.
#include <iostream>
using namespace std;

int main()
{
    int rows = 0;
    cout << "Enter the number of rows :";
    cin >> rows;

    int i = 1;

    while (i <= rows)
    {
        int j = 1;
        while (j <= rows)
        {
            cout << " * ";
            j++;
        }
        cout << endl;
        i++;
    }
    return 0;
}
// output :
// Enter the number of rows :4
//  *  *  *  * 
//  *  *  *  * 
//  *  *  *  * 
//  *  *  *  * 