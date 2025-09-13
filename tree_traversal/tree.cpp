#include <iostream>
using namespace std;
#define MAX 26

int tree[MAX][3];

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
        char node_char, left, right;
        cin >> node_char >> left >> right;
        int node = node_char - 'A';
        if(left == '.') {
            tree[node][0]= -1;
        } else{
            tree[node][0] = left - 'A';
        }

        if(right == '.'){
            tree[node][1] = -1;
        } else {
            tree[node][1] = right - 'A';
        }
    }
    for(int i=0; i<MAX; i++){
        for(int j=0; j<3; j++){
            cout << tree[i][j] << " ";
        }
        cout << endl;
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
    cout << (char)(now + 'A'); // 출력할 때만 char로 강제 형변환
    preOrder(tree[now][0]); // 왼쪽 자식 순회
    preOrder(tree[now][1]);
}
void inOrder(int now){
    if (now == -1){
        return;
    }
    inOrder(tree[now][0]);
    cout << (char)(now + 'A');
    inOrder(tree[now][1]);
}
void postOrder(int now){
    if (now == -1){
        return;
    }
    postOrder(tree[now][0]);
    postOrder(tree[now][1]);
    cout << (char)(now + 'A');
}