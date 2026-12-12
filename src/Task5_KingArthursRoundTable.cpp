#include <iostream>
using namespace std;
const int MAX_N = 16;

void seatKnights(int n, bool friends[][MAX_N], int seating[]){

    int total_masks = 1 << n;
    //we made them static to prevent static overflow
    //dp[mask][u] = true if we can seat the subset 'mask' starting at 0 and ending at u
    static bool dp[1 << MAX_N][MAX_N];
    //parent[mask][u] = the knight seated right before u in that valid chain
    static int parent[1 << MAX_N][MAX_N];

    //initialize DP and parent tables
    for (int mask = 0; mask < total_masks; mask++)
    {
        for (int u = 0; u < n; u++)
        {
            dp[mask][u] = false;
            parent[mask][u] = -1;
        }
    }
    //base case: seat Knight 0 first
    dp[1 << 0][0] = true; 
    for (int mask = 1; mask < total_masks; mask++){

        for (int u = 0; u < n; u++){
            if (!dp[mask][u])
                continue;
            // Try extending the seating chain from u to an unseated friend v
            for (int v = 0; v < n; v++)//tring other knights to see if they can be seated 
                if (!(mask & (1 << v)) && friends[u][v])//Knight v is not seated yet,u and Knight v are friends
                {
                    int next_mask = mask | (1 << v);//, creating the new subset that includes Knight
                    if (!dp[next_mask][v]) //have we found this way before? if not, we can update the dp and parent tables
                    {
                        dp[next_mask][v] = true;
                        parent[next_mask][v] = u;
                    }
                }
            }
        }
//find the last knight who can wrap around to sit next to Knight 0
    int full_mask = total_masks - 1;//represents all n knights seated
    //looking for any ending knight u where all knights are
    //seated and u is friends with Knight 0
    int last = -1;
    for (int u = 1; u < n; u++)
    {
        if (dp[full_mask][u] && friends[u][0])
        {
            last = u;//saves that final knight and stops searching
            break;
        }
    }

    //reconstruct the circular seating backwards using the parent table
    int curr = last;
    int mask = full_mask;
    for (int pos = n - 1; pos >= 0; pos--)
    {
        seating[pos] = curr;
        int prev = parent[mask][curr];
        mask ^= (1 << curr); // Remove curr from the bitmask
        curr = prev;
    }
}

int main()
{
    int n;
    cin >> n;

    bool friends[MAX_N][MAX_N];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int val;
            cin >> val;
            friends[i][j] = (val == 1);
        }
    }

    int seating[MAX_N];
    seatKnights(n, friends, seating);

    cout << "Circular Seating: ";
    for (int i = 0; i < n; i++)
    {
        cout << seating[i] << " ";
    }
    cout << endl;

    return 0;
}