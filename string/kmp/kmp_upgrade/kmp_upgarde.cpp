#include <iostream>
#include <vector>

using namespace std;

vector<int> nt;
vector<int> idx_vector;

void InitNext(string p) {
    int M = p.size();
    int i = 0, j = 0;
    for (i = 0, j = -1; i < M; i++, j++) {
        nt.push_back(j);
        while ((j >= 0) && (p[i] != p[j])) j = nt[j];
    }
}

void InitNext_2(string p) {
    int M = p.size();
    int i = 0, j = 0;
    for (i = 0, j = -1; i < M; i++, j++) {
        if (j != -1 && p[i] == p[j]) nt.push_back(nt[j]);
        else nt.push_back(j);
        while ((j >= 0) && (p[i] != p[j])) j = nt[j];
    }
}


int KMP(string p, string t) {
    int M = p.size();
    int N = t.size();
    InitNext(p);
    int i = 0, j = 0;
    for (i = 0, j = 0; j < M && i < N; i++, j++) {
        while ((j >= 0) && (t[i] != p[j])) j = nt[j];
    }
    if (j == M) return i - M;
    else return i;
}

void KMP_2(string p, string t) {
    int M = p.size();
    int N = t.size();
    InitNext(p);
    int i = 0, j = 0;
    for (i = 0, j = 0; i < N; i++, j++) {
        if (j == M) {
            idx_vector.push_back(i - M);
            j = -1;
        }
        while ((j >= 0) && (t[i] != p[j])) j = nt[j];

    }
}

void displayNext() {
    for (int i = 0; i < nt.size(); i++) {
        cout << nt[i] << "\n";
    }
}

int main() {
    string str1;
    string str2;
    cin >> str1 >> str2;

    InitNext(str1);

    displayNext();

    //cout << KMP(str1, str2);

    //KMP_3(str1, str2);
    //for (int i = 0; i < idx_vector.size(); i++) {
    //   cout << idx_vector[i] << " ";
    //}

    return 0;
}