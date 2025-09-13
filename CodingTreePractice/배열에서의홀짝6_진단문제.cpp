#include <iostream>
using namespace std;
int main() {
    int n;
    int input[100];
    int arr1[100];
    int index1 =0;
    int arr2[100];
    int index2 =0;
    cin >> n;
    for(int i=0; i<n; i++){
        cin >> input[i];
        if(input[i]%3==0){
            //3의 배수
            arr1[index1] = input[i];
            index1++;
        } else if(input[i]%3!=0) {
            //3의배수 아님
            arr2[index2] = input[i];
            index2++;
        }
    }
    for(int i=0; i<index1; i++){
        cout << arr1[i] << " ";
    }
    for(int i=0; i<index2; i++){
        cout << arr2[i] << " ";
    }

    
    return 0;
}