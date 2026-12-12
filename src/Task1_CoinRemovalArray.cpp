#include <iostream>
using namespace std;

const int MAX_N = 1000;

struct Result
{
    bool possible;
    int flips[MAX_N];
    int flipCount; //tells us the valid counts
};

Result removeCoins(int n, char coins[])
{
    Result res;
    int heads = 0;
    res.flipCount = 0;

    for (int i = 0; i < n; i++)
    {
        if (coins[i] == 'H')
            heads++;
    }
    //to be possible odd number of heads is required
    res.possible = (heads % 2 != 0);
    if (!res.possible) return res;

    //greedy checking from left to right, if we find a head we flip it and the next coin, and record the index of the head in the flips array,removing it with backword domino
    int left_bound = 0;
    for (int i = 0; i < n; i++)
    {
        if (coins[i] == 'H')
        {
            //flipping right neighbour if it exists
            if (i + 1 < n) 
                coins[i + 1] = (coins[i + 1] == 'H') ? 'T' : 'H';

          //remove index i first, then clear backwards down to left_bound
            for (int j = i; j >= left_bound; j--)
            {
                res.flips[res.flipCount] = j;
                res.flipCount++;
            }

            left_bound = i + 1;
        }
    }

    return res;
}
int main()
{
    int n;
    cin >> n;
    char coins[MAX_N];
    for (int i = 0; i < n; i++)
    {
        cin >> coins[i];
    }
    Result ans = removeCoins(n, coins);
    cout << "Possible: " << (ans.possible ? "true" : "false") << endl;
    if (ans.possible)
    {
        for (int i = 0; i < ans.flipCount; i++)
            cout << ans.flips[i] << " ";
        cout << endl;
     }

    return 0;
}