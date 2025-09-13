#include <iostream>

using namespace std;

int n = 8; //배열의 크기
int sorted[8]; // 정렬에 사용되는 배열은 전역변수로 선언해야함 (병합정렬) << 기존 데이터를 담을 추가 적인 공간이 필요하다는 점에서 공간복잡도 문제가 있음(not inplace)


// 분할 정복
// 합병 정렬 : 일단 반으로 쪼개고 나중에 합쳐서 정렬을 한다
// 정확히 반절씩 나누어 분할을 진행하기 때문에 항상 nlogn

//s-> 시작점, middle -> 중간점, e->끝점
void merge(int n, int arr[], int s, int middle, int e){
    int i = s;
    int j = middle + 1;
    int k = s;
    // 작은 순서대로 배열에 삽입
    while (i<= middle && j <= e) {
        if(arr[i] <= arr[j]){
            sorted[k] = arr[i];
            i++;
        } else {
            sorted[k] = arr[j];
            j++;
        }
        k++;
    }
    // 남은 데이터도 삽입
    if (i>middle){ // 남은 값 중 middle보다 큰 i의 값(오른쪽)
        for(int t=j; t<= e; t++){ // 오른쪽 배열 값
            sorted[k] = arr[t];
            k++;
        }
    }else{ // 남은 값 중 middle 보다 작은 값들
        for(int t=i; t<=middle; t++) { // 왼쪽 배열값
            sorted[k] = arr[t];
            k++;
        }
    }
    // 정렬된 배열을 삽입
    for(int t=s; t<=e; t++){
        arr[t] = sorted[t];
    }
}

void mergeSort(int arr[], int s, int e){
    // 크기가 1보다 큰 경우
    if(s < e){
        int middle = (s+e)/2; // 정중앙을 가리킨다.
        mergeSort(arr, s, middle);//중앙의 왼쪽에 대해 정렬
        mergeSort(arr,middle+1,e);//중앙의 오른쪽에 대해 정렬
        merge(n, arr, s, middle, e);// 분할한 배열을 합쳐준다
    }
}

int main() {
    int sortArr[8] = {7,6,5,8,3,5,9,1}; // 정렬할 배열
    mergeSort(sortArr, 0, n - 1);
    cout << "Merge Sort 결과 : ";
    for(int i = 0 ; i < n ;i++) {
        cout << sorted[i]  << " ";    
    }
    cout << endl;

    return 0;
}