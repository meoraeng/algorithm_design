#include <iostream>

using namespace std;

// insertion sort
// 1. 배열의 첫 번째 요소는 이미 정렬된 것으로 간주한다
// 2. 다음 요소부터 시작해서 배열을 순회한다.
// 3. 각 요소를 배열의 앞쪽에 있는 정렬된 부분과 비교하여 적절한 위치에 삽입
// 4. 요소를 삽입한 후에는 삽입된 요소를 기준으로 앞쪽에 있는 요소들과 비교하여 적절한 위치에 계속 삽입
// 5. 배열의 끝까지 위 과정을 반복
void insertionSort(int n, int arr[]){
    int i, j; // 반복문 및 삽입 위치를 나타내는 변수 선언
    int tmp; // 현재 요소를 임시로 저장하는 변수

    for (i = 1; i < n; i++) { // 배열의 두 번째 요소부터 시작하여 마지막 요소까지 반복
        tmp = arr[i]; // 현재 요소를 임시 변수에 저장
        j = i - 1; // 현재 요소의 이전 위치를 가리키는 인덱스 초기화

        // 현재 요소를 정렬된 부분과 비교하여 적절한 위치에 삽입
        while (j >= 0 && arr[j] > tmp) { // 정렬된 부분을 역순으로 탐색하면서
            arr[j+1] = arr[j]; // 현재 요소보다 큰 값을 오른쪽으로 이동
            j--; // 인덱스를 이전 위치로 이동하여 이전 요소와 비교
        }
        arr[j+1] = tmp; // 적절한 위치에 현재 요소를 삽입
    }
}


int main() {
    int n = 5; //배열의 크기
    int arr[] = {2, 5, 3, 7, 8}; // 정렬할 배열

    insertionSort(n,arr);
    cout << "Insertion Sort 결과 : ";
    for(int i = 0 ; i < n ;i++) {
        cout << arr[i]  << " ";    
    }
    cout << endl;

    return 0;
}