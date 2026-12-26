/* An election is contested by 5 candidates.
The candidates are numbered 1 to 5 and the voting is done by marking the candidate 
number on the ballot paper. Develop an application to read the ballots and count the votes 
cast for each candidate using an array variable count. In case, a number read is outside the 
range 1 to 5, the ballot should be considered as a 'spoilt ballot' and the program should also 
count the number of spoilt ballots.
*/
#include <iostream>
using namespace std;
int main()
{
    int count[6] = {0};
    int ballot, spoilt = 0, n;
    cout << "Enter the number of ballots: ";
    cin >> n;
    cout << "Enter the candidate number on each ballot:\n";
    for (int i = 1; i <= n; i++)
    {
        cin >> ballot;
        if (ballot >= 1 && ballot <= 5)
            count[ballot]++;
        else
            spoilt++;
    }
    cout << "\nVoting Results:\n";
    for (int i = 1; i <= 5; i++)
    {
        cout << "Candidate " << i << ": "  << count[i] << " votes" << endl;
    }
    cout << "Spoilt ballots: " << spoilt << endl;
    return 0;
}
