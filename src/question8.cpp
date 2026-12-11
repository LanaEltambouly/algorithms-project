#include<bits/stdc++.h>
using namespace std;
//represent tromino in struct 
struct tromino{
    pair<int,int> cells[3];//each tromino consist of 3 cells each cell has x,y coordinates
    string color;//color of placed tromino
};

void solve(int top_row,int left_col,int size,int miss_row,int miss_col,vector<tromino>&tiles){
//top_row and left col this start of each sub board
//miss_row and miss_col the coordinates of fake or missing square in each sub board
//tiles: number of trominos we have 
//size of our board 
if(size==2){
    tromino t;
    int index=0;
    for(int r=top_row;r<top_row+2;++r){
        for(int c=left_col;c<left_col+2;++c){
            if(r!=miss_row||c!=miss_col){
                //if they aren't a missing or fake 
            t.cells[index++]={r,c};//place in this coordinate part from tromino    
            }}}
             t.color=((top_row/2+left_col/2)%2!=0)?"YELLOW":"GREEN";//tromino coloring odd green ,even yellow in 2*2 board
                tiles.push_back(t);
            return;
            
            }
 //DIVIDEE
 int middle=size/2;
 int mid_row=top_row+middle;
int mid_col=left_col+middle;
//get at which quadrant we have missing sqaure: 0 = TL, 1 = TR, 2 = BL, 3 = BR
int miss_Quad=(miss_row>=mid_row?2:0)+(miss_col>=mid_col?1:0);
//create top left and leftcol for the 4 quadrants
int qTop[4]  = {top_row, top_row, mid_row, mid_row};
int qLeft[4] = {left_col, mid_col, left_col, mid_col};
//create inner corner for the coordinates from 4 quadrants that touch the center

// Inner corner of each quadrant touching the center
    pair<int, int> center[4] = {
        {mid_row - 1, mid_col - 1}, // 0: TL
        {mid_row - 1, mid_col},     // 1: TR
        {mid_row,     mid_col - 1}, // 2: BL
        {mid_row,     mid_col}      // 3: BR
    };
    //add blue tromino in center!

    tromino center_tile;
    center_tile.color="BLUE";
    int index=0;

    for(int q=0;q<4;++q){
        if(q!=miss_Quad){
        center_tile.cells[index++]=center[q];
        }
    }
    tiles.push_back(center_tile);
    // Conquer: solve all 4 half-sized quadrants recursively
    for (int q = 0; q < 4; ++q) {
        int nextMissRow = (q == miss_Quad) ? miss_row : center[q].first;//discover row of fake or missed one
        int nextMissCol = (q == miss_Quad) ? miss_col : center[q].second;//and it's col too
        solve(qTop[q], qLeft[q], middle, nextMissRow, nextMissCol, tiles);//call the solve or the divide phase till we reach to base case
    }}

    //method to call it from main 

    vector<tromino>tiletromino(int n,int missingrow,int missingcol){
//create vector of tiles 
vector<tromino>tiles;
int board_size=1<<n; //2^n board
//call solve function 

solve(0,0,board_size,missingrow,missingcol,tiles);
return tiles;}

int main(){
    //example
    vector<tromino>tiles=tiletromino(2,0,0);//4*4 board and missing one at 0,0 coordinate
    for (const auto& t : tiles) {
        cout << t.color << ": ";
        for (int i = 0; i < 3; ++i) {
            cout << "(" << t.cells[i].first << "," << t.cells[i].second << ") ";
        }
        cout << "\n";
    }
    return 0;





}