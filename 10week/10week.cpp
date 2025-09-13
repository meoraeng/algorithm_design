#include <iostream> 

using namespace std; 

int a[1000001];
 
int main() 
{ 
    ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
 
    int n;
    a[3] = 0;
    a[4] = 1;
 
    for (int i=5; i<=1000001; i++)
        a[i] = a[(i+1)/2] + 2;
    
    cin >> n;
    cout << a[n];
 
    return 0; 
} 