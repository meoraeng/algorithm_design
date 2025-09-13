#include <iostream>

using namespace std;


// 선택 정렬 : 가장 작은걸 선택해서 제일 앞으로 보낸다.
void selectionSort(int n, int arr[]){
    int i, j, min, index, temp;
    for (i=0; i < n; i++){
        min = 9999; // 배열의 모든 원소들보다 큰 숫자
        for (j=i; j<n; j++){
            if(min > arr[j]){
                min = arr[j];
                index = j;
            }
        }
        temp = arr[i];
        arr[i] = arr[index];
        arr[index] = temp;
    }
}


int main() {
    int n = 10; //배열의 크기
    int arr[] = {1, 10, 9, 7, 5, 6, 3, 4, 2 ,8}; // 정렬할 배열

    selectionSort(n,arr);
    cout << "Selection Sort 결과 : ";
    for(int i = 0 ; i < n ;i++) {
        cout << arr[i]  << " ";    
    }
    cout << endl;

    return 0;
}