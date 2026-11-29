// I poured my heart into writing this code! If it helps you even a little, please consider leaving a star on GitHub—your support truly means the world to me.
#include <iostream>
using namespace std;

int main()
{
    int n;
    cout << "Enter number of row in interger :";
    cin >> n;

    int i = 1;
    while (i <= n)
    {
        int j = 1;
        while (j <= n)
        {
            cout << n-j+1 << " ";
            j++;
        }
        cout<<endl;
        i++;
    }
    
return 0;
}
// output :
// Enter number of row in interger :5
// 5 4 3 2 1 
// 5 4 3 2 1 
// 5 4 3 2 1 
// 5 4 3 2 1 
// 5 4 3 2 1 