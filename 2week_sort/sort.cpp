#include <iostream>
using namespace std;
// 정렬 함수
void MySort(int arr[], int n) {
//TODO
    int temp;
    for (int i=0; i<n-1 ; i++){
        for (int j=i+1; j < n; j ++){
            if(arr[i] > arr[j]){
                temp=arr[i];
                arr[i]=arr[j];
                arr[j] = temp;
            }

        }
    }
}
int main() {
    int n;
    cin>>n;//첫 번째 줄에서n을 입력받음
    int* numbers = new int[n]; // 동적으로 정수 배열을 할당
    // 두 번째 줄에서 n개의 정수를 입력받음 
    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
    }
    // 버블 정렬 수행 
    MySort(numbers, n);
    // 정렬된 배열 출력
    for (int i = 0; i < n; i++) {
        cout << numbers[i] << " "; 
    }
    return 0; 
}