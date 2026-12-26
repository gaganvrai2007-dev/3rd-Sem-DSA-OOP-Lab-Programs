#include <iostream>
using namespace std;

int main()
{
    int temp[5][6];
    int max, min, maxCity, maxDay, minCity, minDay;

    cout << "Enter temperatures for 5 cities and 6 days:\n";

    for(int i = 0; i < 5; i++)
        for(int j = 0; j < 6; j++)
            cin >> temp[i][j];

    max = min = temp[0][0];
    maxCity = minCity = 0;
    maxDay = minDay = 0;

    for(int i = 0; i < 5; i++)
    {
        for(int j = 0; j < 6; j++)
        {
            if(temp[i][j] > max)
            {
                max = temp[i][j];
                maxCity = i;
                maxDay = j;
            }

            if(temp[i][j] < min)
            {
                min = temp[i][j];
                minCity = i;
                minDay = j;
            }
        }
    }

    cout << "Highest temperature = " << max;
    cout << "\nCity = " << maxCity + 1;
    cout << ", Day = " << maxDay + 1;

    cout << "\nLowest temperature = " << min;
    cout << "\nCity = " << minCity + 1;
    cout << ", Day = " << minDay + 1;

    return 0;
}