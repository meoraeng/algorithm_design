#include<iostream>
using namespace std;
int d[1000];
int n;

int main(){
    cin >> n;
    d[0]=0;
    d[1]=1;

    for(int i=2; i<=n; i++){
        d[i] = d[i-1] + d[i-2];
    }
    cout << d[n] << endl;

    return 0;
}