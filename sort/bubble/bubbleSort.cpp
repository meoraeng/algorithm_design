#include <iostream>

using namespace std;

// void exchangeSort(int n, int arr[]){
//     int i, j;

//     for (i=1; i<= n-1; i++){
//         for(j=0; j<=n; j++){
//             if (arr[j] < arr[i]){ 
//                 int temp = arr[i];
//                 arr[i] = arr[j];
//                 arr[j] = temp;
//             }
//         }

//         // i 번째 정렬 결과 출력
//         for (int c=0; c<n; c++){
//             cout << arr[c] << " ";
//         }
//         cout << endl;
//     }
// }

void bubbleSort(int n, int arr[]) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // 현재 요소와 다음 요소를 비교하여 정렬
            if (arr[j] > arr[j + 1]) {
                // 두 요소를 교환
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }

        // i 번째 정렬 결과 출력
        for (int c=0; c<n; c++){
            cout << arr[c] << " ";
        }
        cout << endl;
    }
}

int main() {
    int n = 5; //배열의 크기
    int arr[] = {5, 3, 7, 2, 8}; // 정렬할 배열

    // exchangeSort(n,arr);
    bubbleSort(n,arr);
    cout << "Bubble Sort 결과 : ";
    for(int i = 0 ; i < n ;i++) {
        cout << arr[i]  << " ";    
    }
    cout << endl;

    return 0;
}