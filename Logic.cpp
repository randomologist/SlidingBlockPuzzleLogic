#include <iostream>
#include <vector>
#include <random>
#include <utility>
#include <string>
using namespace std;
struct puzzle{
    int rows;
    int cols;
    int atPos = 0;
    vector<char> board;
    vector<char> goal;
    puzzle(int r,int c){
        //assumes proper sizing
        rows = r;
        cols = c;
        int rxc=r*c;
        for(int i = 64; i<64+(rxc); i++){
            board.push_back(static_cast<char>(i));
        }
        goal = board;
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

    bool move(char val){
        //left check/swap
        if(atPos % cols !=0 && board[atPos-1] == val){
            //cout <<"leftswap"<<endl;
            swap(board[atPos],board[atPos-1]);
            atPos = atPos-1;
            return true;
        }
        //right check/swap
        else if((atPos+1) % cols !=0 && board[atPos+1] == val){
            //cout <<"rightswap"<<endl;
            swap(board[atPos],board[atPos+1]);
            atPos = atPos+1;
            return true;
        }
        //up check/swap
        else if(atPos-cols >=0 && board[atPos-cols] == val){
            //cout <<"upswap"<<endl;
            swap(board[atPos],board[atPos-cols]);
            atPos = atPos-cols;
            return true;
        }
        //down check/swap
        else if(atPos+cols < board.size() && board[atPos+cols] == val){
            //cout <<"downswap"<<endl;
            swap(board[atPos],board[atPos+cols]);
            atPos = atPos+cols;
            return true;
        }
        else{
            return false;
        }

    }

    void printGrid(bool ans = false){
        string out="";
        vector<char>* vec = ans? &goal : &board;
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
    cout << "Your Goal:"<<endl;
    game.printGrid(1);
    cout <<"------------------------"<<endl;
    string input;
    char uMove;
    while(game.board != game.goal){
        game.printGrid();
        cout << "Move? (or type goal to view your goal again)"<<endl;
        cin >> input;
        if(input == "goal"){
            cout << "Your Goal:"<<endl;
            game.printGrid(1);
            cout <<"------------------------"<<endl;
        }
        else if(input.length() >1){
            cout << "Invalid move(move must be a single character)"<<endl;
        }
        else{
            uMove = input[0];
            if(!game.move(uMove)){//if move is invalid
             cout << "Invalid move"<<endl;   
            }
        }
    }
    cout << "Your Goal:"<<endl;
    game.printGrid(1);
    cout <<"------------------------"<<endl;
    game.printGrid();
    cout << "Solved!"<<endl;
}

