#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
using namespace std;



int main(void){
    int ten_rule;
    vector<int> two_rule(8);
    cin >> ten_rule;
    if(ten_rule < 0 || ten_rule > 255){
        cout << "this rule is nothing" << endl;
        return 0;
    }
    int ten_to_two = ten_rule;
    for(int i = 0; i<8; i++){
        if(ten_to_two >= pow(2,7-i)){
            ten_to_two = ten_to_two - pow(2,7-i);
            two_rule[7-i] = 1;
        }
        cout << two_rule[7-i];
    }
    cout << endl;

    //以上　10進数を２進数に変換した。

    string file_name = "rule" + to_string(ten_rule) + ".txt";
    ofstream ost(file_name);
    if(!ost){
        cerr << "Cannot open output.txt" << endl;
        exit(1);
    }
    vector<int> cell(401);
    vector<int> new_cell(401);
    cell[200] = 1;
    for(int j = 0; j < 200; j++){
        new_cell[0] = two_rule[cell[400] * 4 + cell[0] * 2 + cell[1] * 1];
        if(new_cell[0] == 1){
            ost << "#";
        }else{
            ost << " ";
        }
        for(int i = 1; i < 400; i++){
            new_cell[i] = two_rule[cell[i-1] * 4 + cell[i] * 2 + cell[i+1] * 1];
            if(new_cell[i] == 1){
            ost << "#";
            }else{
            ost << " ";
            }
        }
        new_cell[400] = two_rule[cell[399] * 4 + cell[400] * 2 + cell[0] * 1];
        if(new_cell[400] == 1){
            ost << "#";
        }else{
            ost << " ";
        }
        ost << endl;
        for(int i = 0; i < 401; i++){
            cell[i] = new_cell[i];
        }
    }
    ost.close();
    return 0;
}