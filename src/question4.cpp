#include <bits/stdc++.h>
using namespace std;
vector<char> point_coloring(int n, const vector<pair<int, int>> &points)
{
    vector<char> colors(n, 'B');   // initialize the whole grid with black
    unordered_map<int, int> ytoID; // convert the y point to a certain ID on which horizontal line
    unordered_map<int, int> xtoID; // convert x to a certain ID on which vertical line

    // points belong to the same line with a certain ID we can know points exist on this line
    vector<vector<int>> linepoints;
    vector<int> balance; // each line balance

    // helper function to detect lineID since we map x,y in our ID grid
    auto getLineId = [&](unordered_map<int, int> &mp, int coordinate)
    {
        auto it = mp.find(coordinate);
        if (it != mp.end())
            return it->second;                        // return id for that coordinateinate
        int id = static_cast<int>(linepoints.size()); // since we have 5 lines from 0 to 4 new ID will be 5
        mp[coordinate] = id;                          // create a new ID for that coordinate
        linepoints.push_back({});                     // still no points on that line
        balance.push_back(0);
        return id;
    };

    // for which point we have we need to add it's horizontal ID and vertical id
    vector<int> Points_H(n), Points_V(n);
    // since we have N points move on each create it's HZ,V ID
    for (int i = 0; i < n; ++i)
    {
        int x = points[i].first;
        int y = points[i].second;

        int h = getLineId(ytoID, y); // get it's HZ ID
        int v = getLineId(xtoID, x); // get it's V ID
        Points_H[i] = h;
        Points_V[i] = v;
        // add this point on horizontal line and vertical line
        linepoints[h].push_back(i);
        linepoints[v].push_back(i);
        // balance of horizontal and vertical lines =1 in the beginning since all start black
        balance[h] += 1;
        balance[v] += 1;
    }

    // iterative imporvement
    // every line with balance >=2 need fixing
    int number_lines = linepoints.size();
    for (int start = 0; start < number_lines; ++start)
    {
        // move on each line in the grid to see if it's broken
        // fix this line until it' balanced
        while (balance[start ]>= 2)
       {
            vector<int> trail;
            vector<bool> used(n, false);
            vector<int> ptr(number_lines, 0); // 1. Add this: next index to check per line
            int currLine = start;
            char wantColor = 'B';
            while (true)
            {
                int chosen = -1;
                // 2. Replace your for-loop with this while-loop
                while (ptr[currLine] < (int)linepoints[currLine].size())
                {
                    int pt = linepoints[currLine][ptr[currLine]++]; // 3. Move pointer forward
                    if (!used[pt] && colors[pt] == wantColor)
                    {
                        chosen = pt;
                        break;
                    }
                }
                used[chosen] = true;
                trail.push_back(chosen);
                // If we are currently on its row, jump to its column; if we are on its column, jump to its row.
                int nextLine = (Points_H[chosen] == currLine) ? Points_V[chosen] : Points_H[chosen];
                // stopping conditions
                if (wantColor == 'B' && balance[nextLine] >= 1)
                    break;
                if (wantColor == 'W' && balance[nextLine] <= -1)
                    break;
                // if not prepare next step
                currLine = nextLine;
                wantColor = (wantColor == 'B') ? 'W' : 'B';
            }
            // switch them all from b to w and viceverse
            for (int pt : trail)
            {
                if (colors[pt] == 'B')
                {
                    colors[pt] = 'W';
                    balance[Points_H[pt]] -= 2;
                    balance[Points_V[pt]] -= 2;
                }
                else
                {
                    colors[pt] = 'B';
                    balance[Points_H[pt]] += 2;
                    balance[Points_V[pt]] += 2;
                }
            }
        }
    }
    return colors;
}

int main()
{
    // Our 5-point example: (x, y) coordinates
    vector<pair<int, int>> points = 
{{0,3},{1,3},{4,3},{6,3}, {0,2},{2,2},{3,2},{5,2}, {1,1},{3,1},{5,1},{6,1}, {1,0},{2,0},{4,0},{6,0}};
    vector<char> colors = point_coloring(static_cast<int>(points.size()), points);

    for (size_t i = 0; i < points.size(); ++i)
    {
        cout << "(" << points[i].first << ", " << points[i].second << ") -> "
             << colors[i] << "\n";
    }
    return 0;
}