#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include <unistd.h>
using namespace std;

int main(void){
    vector<vector<int>> cell(22, vector<int>(22, 0));
    vector<vector<int>> next_cell(22, vector<int>(22, 0));
    //初期条件を決めて
    cell[1][2] = 1;
    cell[2][3] = 1;
    cell[3][1] = 1;
    cell[3][2] = 1;
    cell[3][3] = 1;

    for(int y = 1; y < 21; y++){
        for(int x = 1; x < 21; x++){
            next_cell[x][y] = cell[x][y];
            if(cell[x][y] == 1){
                cout << '#';
            }else{
                cout << ' ';
            }
        }
        cout << endl;
    }
    for(int n = 0; n < 100; n++){
        for(int y = 1; y < 21; y++){
            for(int x = 1; x < 21; x++){
                int lifecount = 0;
                for(int j = -1; j < 2; j++){
                    for(int i = -1; i < 2; i++){
                        if(cell[x+i][y+j] == 1){
                            lifecount++;
                        }
                    }
                }
                if(cell[x][y] == 0){
                    if(lifecount == 3){
                        next_cell[x][y] = 1;
                    }
                }else{
                    if(lifecount < 3 || lifecount > 4){
                        next_cell[x][y] = 0;
                    }
                }

            }
        }
        usleep(100000);
        system("clear");
        for(int y = 1; y < 21; y++){
            for(int x = 1; x < 21; x++){
                cell[x][y] = next_cell[x][y];
                if(cell[x][y] == 1){
                    cout << '#';
                }else{
                    cout << ' ';
                }
            }
            cout << endl;
        }
    }
}