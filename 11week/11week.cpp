#include <iostream>
#include <algorithm>
#include <climits>
 //k 값을 통해 이전 행렬 값을 알 수 있다
using namespace std;
 
int n;
const int max_n = 501;
int m[max_n][2];
 

int dp[max_n][max_n];


void order(int i, int j) {
    if (i == j) cout << "M" << i;
    else {
    int k = m[i][j];
    cout << "(";
    order(i,k);
    cout << "*";
    order(k+1,j);
    cout << ")";
    }
}

int main(){
    ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
    
    cin >> n;
    for(int i=1;i<=n;i++){
        cin >> m[i][0] >> m[i][1];
    }
    for(int i=1; i<n; i++){
        for(int j=1; i+j<=n; j++){
            dp[j][i+j] = INT_MAX;
            for(int k=j; k<=i+j; k++){
                dp[j][i+j] = min(dp[j][i+j], dp[j][k] + dp[k+1][i+j] + m[j][0]*m[k][1]*m[i+j][1]);
            }
        }
    }
 
    cout << dp[1][n] << endl;
    order(1,n);
    
 
    return 0;
}