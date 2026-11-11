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
    string Number_aminoacid;    //trainデータのアミノ酸配列の個数
    getline(train,Number_aminoacid);
    string answer[stoi(Number_aminoacid)];
    for(int i = 0; i < 20; i++){
        amino_to_index[amino_order[i]] = i;
    }
    //アミノ酸配列を出現確立に変換
    int amino_frequency[stoi(Number_aminoacid)][20];
    double amino_probability[stoi(Number_aminoacid)][20];   //アミノ酸の出現確立
    for(int i = 0; i < stoi(Number_aminoacid); i++){    //trainデータのi個目のアミノ酸配列について
        string amino_data;
        getline(train,amino_data);
        string amino_sequence;  //アミノ酸配列
        train >> amino_sequence;
        train >> answer[i];
        for(int j = 0; j < amino_sequence.size() ; j++){
            amino_frequency[i][amino_to_index[amino_sequence[j]]]++;
        }
        for(int j = 0; j < 20; j++){
            amino_probability[i][j] = amino_frequency[i][j] / amino_sequence.size();
        }
    }
    
    //testファイル開く
    ifstream test("test_mitochondrion_cytoplasm_dataset.txt");
    if(!test){
        cout << "Cannot open train_mitochondrion_cytoplasm_dataset.txt" << endl;
        exit(1);
    } 
    //テストデータのアミノ酸の出現確立を作る
    string Number_test_aminoacid;    //testデータのアミノ酸配列の個数
    getline(test,Number_test_aminoacid);
    string correct[stoi(Number_test_aminoacid)];
    int test_amino_frequency[stoi(Number_test_aminoacid)][20];
    double test_amino_probability[stoi(Number_test_aminoacid)][20];   //アミノ酸の出現確立
    for(int i = 0; i < stoi(Number_test_aminoacid); i++){    //testデータのi個目のアミノ酸配列について
        string test_amino_data;
        getline(test,test_amino_data);
        string test_amino_sequence;  //アミノ酸配列
        test >> test_amino_sequence;
        test >> correct[i];
        for(int j = 0; j < test_amino_sequence.size() ; j++){
            test_amino_frequency[i][amino_to_index[test_amino_sequence[j]]]++;
        }
        for(int j = 0; j < 20; j++){
            test_amino_probability[i][j] = test_amino_frequency[i][j] / test_amino_sequence.size();
        }
    }
    //テストデータから一番近いtrainデータを探す
    string prediction[stoi(Number_test_aminoacid)];
    for(int i = 0; i < stoi(Number_test_aminoacid); i++){
        int nearist_amino;  //一番近いtrainデータのアミノ酸がファイルの上から何個目か
        double nearist_distance = 10000;
        for(int j = 0; j < stoi(Number_aminoacid); j++){
            double distance;
            for(int k = 0; k < 20; k++){
                distance += (amino_frequency[j][k] - test_amino_frequency[i][k])*(amino_frequency[j][k] - test_amino_frequency[i][k]);
            }
            if(distance < nearist_distance){
                nearist_distance = distance;
                nearist_amino = j;
            }
        }
        prediction[i] = answer[nearist_amino];
    }
    //Balanced Accuracyを求める
    double Balanced_Accuracy;
    double TP = 0, FN = 0, FP = 0, TN = 0;
    for(int i = 0; i < stoi(Number_test_aminoacid); i++){
        if(correct[i] == "1" && prediction[i] == "1"){
            TP++;
        }else if(correct[i] == "1" && prediction[i] == "0"){
            FN++;
        }else if(correct[i] == "0" && prediction[i] == "1"){
            FP++;
        }else{
            TN++;
        }
    }
    Balanced_Accuracy = ((TP/(TP+FN)) + (TN/(TN+FP))) / 2;
    cout << Balanced_Accuracy << endl;
}

// Balanced_Accuracyを表示させられなかった。