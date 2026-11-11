#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>

using namespace std;

int main(void){
    //trainファイル開く
    ifstream train("train_mitochondrion_cytoplasm_dataset.txt");
    if(!train){
        cout << "Cannot open train_mitochondrion_cytoplasm_dataset.txt" << endl;
        exit(1);
    }  
    //各アミノ酸に番号を振る
    string amino_order = "ACDEFGHIKLMNPQRSTVWY";
    map<char, int> amino_to_index;  //アミノ酸のアルファベット一文字を整数に変換する道具
    for(int i = 0; i < 20; i++){
        amino_to_index[amino_order[i]] = i;
    }
    //アミノ酸配列を出現確立に変換
    string Number_aminoacid;    //trainデータのアミノ酸配列の個数
    getline(train,Number_aminoacid);
    int amino_frequency[stoi(Number_aminoacid)][20];
    for(int i = 0; i < stoi(Number_aminoacid); i++){    //trainデータのi個目のアミノ酸配列について
        string amino_data;
        getline(train,amino_data);
        string amino_sequence;  //アミノ酸配列
        train >> amino_sequence;
        for(int j = 0; j < ; j++){
            amino_frequency[i][amino_to_index[amino_sequence[j]]] =+ 1;
        }
    }
}