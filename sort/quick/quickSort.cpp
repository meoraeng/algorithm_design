#include <iostream>

using namespace std;


void quickSort(int *arr, int start, int end){
    if (start >= end) { // 원소가 1개인 경우
        return;
    }

    int pivot = start; // 피벗값은 랜덤설정이므로 우선 첫번째 원소로 임의 설정
    int i = start + 1; // 피벗의 오른쪽부터, 피벗보다 큰 값을 찾아야해서 +1을 해준다(왼쪽출발지점)
    int j = end; //오른쪽부터 작은값을 찾기 위해 왼쪽으로 이동해야해서 j를 둔다(오른쪽출발지점)
    int temp;

    while(i<=j) { // 엇갈릴 떄까지 반복 -> 왼쪽에서 출발한게 오른쪽에서 출발한 것 보다 더 작을때까지만 반복
        while(arr[i]<=arr[pivot]) { // 피벗보다 큰 값을 만날 때 까지
            i++;
        }
        while(arr[j] >= arr[pivot] && j > start){ // 피벗보다 작은 값을 만날 때 까지
            j--;
        }
        if(i>j) { // 현재 엇갈린 상태면 키 값과 교체
            temp = arr[j];
            arr[j] = arr[pivot];
            arr[pivot] = temp;
        } else { // 엇갈리지 않았다면 큰 값과 작은 값을 교체
            temp = arr[j];
            arr[j] = arr[i];
            arr[i] = temp;
        }
    }
    // 엇갈려서 빠져나온 경우
    quickSort(arr, start, j-1); // 왼쪽과
    quickSort(arr, j+1, end); // 오른쪽에서 다시 시작해준다
}

void upgradeQuickSort(int arr[], int l, int r){
    int i,j,m,v,temp;
    if(r-l > 1) {
        m = (l+r)/ 2; //middle
        //l, m, r 끼리 정렬
        if (arr[l] > arr[m]) {
            temp = arr[l];
            arr[l] = arr[m];
            arr[m] = temp;
        }
        if (arr[l] > arr[r]) {
            temp = arr[l];
            arr[l] = arr[r];
            arr[r] = temp;
        }
        if (arr[m] > arr[r]) {
            temp = arr[r];
            arr[r] = arr[m];
            arr[m] = temp;
        }
        //정렬된 m값을 r-1위치에 두기
        temp = arr[m];
        arr[m] = arr[r-1];
        arr[r-1] = temp;
        v = arr[r-1]; //아마 피벗
        i = l;
        j = r-1;
        for(;;){
            while(arr[++i]<v){}
            while(arr[--j]>v){}
            if (i>=j) break; // i와 j가 엇갈릴때까지 i는 오른쪽 j는 왼쪽으로 진행시키면서 값들을 바꿔준다
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        temp = arr[i];
        arr[i] = arr[r-1];
        arr[r-1] = temp;
        upgradeQuickSort(arr,l,i-1);
        upgradeQuickSort(arr,i+1,r);
    }
    else if(arr[l] > arr[r]) {
        temp = arr[l];
        arr[l] = arr[r];
        arr[r] = temp;
    }
}

int main() {
    int n = 8; //배열의 크기
    int sortArr[8] = {7,6,4,8,3,5,9,1}; // 정렬할 배열
    upgradeQuickSort(sortArr, 0, n-1);
    cout << "upgrade quick sort 결과 : ";
    for(int i = 0 ; i < n ;i++) {
        cout << sortArr[i]  << " ";    
    }
    cout << endl;

    return 0;
}