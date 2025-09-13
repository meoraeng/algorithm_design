#include <iostream>
using namespace std;
#define MAX 26

int treeArr[MAX][3];

void preOrder(int now);
void inOrder(int now);
void postOrder(int now);

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N;
    cin >> N;

    for (int i=0; i<N; i++){
        char charNode, left, right;
        cin >> charNode >> left >> right;
        int node = charNode - 'A';
        if(left == '.') {
            treeArr[node][0]= -1;
        } else{
            treeArr[node][0] = left - 'A';
        }

        if(right == '.'){
            treeArr[node][1] = -1;
        } else {
            treeArr[node][1] = right - 'A';
        }
    }

    preOrder(0);
    cout << endl;
    inOrder(0);
    cout << endl;
    postOrder(0);
    cout << endl;
    

    return 0;
}
void preOrder(int now){
    if (now == -1){
        return;
    }
    cout << (char)(now + 'A'); 
    preOrder(treeArr[now][0]);
    preOrder(treeArr[now][1]);
}
void inOrder(int now){
    if (now == -1){
        return;
    }
    inOrder(treeArr[now][0]);
    cout << (char)(now + 'A');
    inOrder(treeArr[now][1]);
}
void postOrder(int now){
    if (now == -1){
        return;
    }
    postOrder(treeArr[now][0]);
    postOrder(treeArr[now][1]);
    cout << (char)(now + 'A');
}