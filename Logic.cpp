#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <utility>
#include <string>
using namespace std;
struct puzzle{
    int rows;
    int cols;
    int atPos = 0;
    vector<char> board;
    vector<char> solved;
    puzzle(int r,int c){
        //assumes proper sizing
        rows = r;
        cols = c;
        int rxc=r*c;
        for(int i = 64; i<64+(rxc); i++){
            board.push_back(static_cast<char>(i));
        }
        solved = board;
        //generate random for shuffle and then shuffle
        random_device rd;
        mt19937 rng(rd());
        //shuffle
        for(int i= (rxc-1);i>=0;i--){
            int j = rng() % (i+1);
            swap(board[i],board[j]);
            //tracking atpos
            if(atPos == i){
                atPos = j;
            }
            else if(atPos ==j){
                atPos = i;
            }
        }
    }
    void printGrid(bool ans = false){
        string out="";
        vector<char>* vec = ans? &solved : &board;
        int pos= 0;
        for(int r =0; r<rows;r++){
            pos = (r*cols);
            for(int c = pos; c<pos+cols;c++){
                out +=vec->at(c);
                out +=' ';
           }
            out +='\n';
        }
        cout << out;
    }
};
int main(){
    int rows;
    int cols;
    bool fits = false;
    while(!fits){
        cout << "Puzzle rows?"<<endl;
        cin >> rows;
        cout << "Puzzle cols?" <<endl;
        cin >> cols;
        if(rows*cols <64){
            fits = true;
        }
        else{
            cout << "Puzzle size must be less than 64" <<endl;
        }
    }
    puzzle game = puzzle(rows,cols);
    game.printGrid();
    game.printGrid(1);
}

