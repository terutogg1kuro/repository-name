#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#define NUM_TISSUES 68
#define NUM_GENES 19594
using namespace std;

void LoadExpressionFile(string file_name,vector<string>& tissue_name, 
    vector<string>& gene_name, vector<vector<double> >& expression_matrix){

        ifstream ifs(file_name);
        if(!ifs){
            cerr << "Cannot open expression file:" << file_name << endl;
            exit(1);
        }
        string tmp;
        ifs >> tmp;

        for(int i = 0; i < NUM_TISSUES; i++){
            ifs >> tissue_name[i];
        }

        for(int i = 0; i < NUM_GENES; i++){
            ifs >> gene_name[i];
            for(int j = 0; j < NUM_TISSUES; j++){
                ifs >> expression_matrix[i][j];
            }
        }
        ifs.close();
}

int main(void){
    vector<string> tissue_name(NUM_TISSUES, "");
    vector<string> gene_name(NUM_GENES, "");
    vector<vector<double> > expression_matrix(NUM_GENES, vector<double>(NUM_TISSUES, 0.0));
    LoadExpressionFile("gene_expression.txt", tissue_name, gene_name, expression_matrix);
     std::vector<double> gene_expression(NUM_GENES, 0.0);
    for(int i = 0; i < NUM_GENES; i++){
            for(int j = 0; j < NUM_TISSUES; j++){
                gene_expression[i] = gene_expression[i] + expression_matrix[i][j];
            }
        }
    for(int i = 0; i < NUM_GENES; i++){
            gene_expression[i] = gene_expression[i] / NUM_TISSUES;
        }
    std::sort(gene_expression.begin(), gene_expression.end(), std::greater<double>{});
    for(int i = 0; i < 5; i++){
        std::cout << gene_name[i] << " " << gene_expression[i] << endl;
    }
vector<double> score(NUM_GENES, 0.0);
std::vector<double> dispersion(NUM_GENES, 0.0);
for(int i = 0; i < NUM_GENES; i++){
    for(int j = 0; j < NUM_TISSUES; j++){
     dispersion[i] =+ (expression_matrix[i][j] - gene_expression[i]) * (expression_matrix[i][j] - gene_expression[i]);
    }
    dispersion[i] = dispersion[i] / NUM_TISSUES;
}

for(int i = 0; i < NUM_GENES; i++){
    score[i] = gene_expression[i] / (0.01 + dispersion[i]);
}
std::sort(score.begin(), score.end(), std::greater<double>{});
    for(int i = 0; i < 5; i++){
        std::cout << score[i] << " " << gene_name[i] << endl;
    }


// 発現量やscoreのソートに対応して遺伝子名の配列を並び替える方法がわかりませんでした。
//そのため上位の遺伝子がわかっていません。以下課題２

vector<double> τ(NUM_GENES, 0);
    for(int i = 0; i < NUM_GENES; i++){
        for(int j = 0; j < NUM_TISSUES; j++){
            τ[i] =+ 1 - (gene_expression[i][j] / gene_expression[i][0]);
        }
        τ[i] = τ[i] / (j - 1);
    }

}

