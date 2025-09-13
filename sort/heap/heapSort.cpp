#include <iostream>

using namespace std;

int swapCount = 0;
int arrSize = 0;
// k번째 노드가 min_heap 조건을 만족하도록 자식(left,right)과 비교하여 더 작은 결과가 아니라면 k노드를 밑으로 내린다.
void heapify(int A[], int k, int N, int K) {
    int left = 2*k; //왼쪽 자식 인덱스
    int right = 2*k + 1; //오른쪽 자식 인덱스
    int idx = k; // 부모 노드 인덱스

    if (right <= N && A[idx] > A[right]){ // right child 인덱스가 트리의 끝자락이냐를 묻는 조건(k가 부모인 서브트리에서 오른쪽자식유무 확인)
        if (A[left] < A[right]){ // 맞으면 값을 비교해서 더 작은쪽을 idx로 설정
            idx = left;           
        }else {
            idx = right;
        }
    } else if (left <= N && A[idx] > A[left]){ // k가 부모인 서브트리에서 오른쪽 자식이 없고 왼쪽 자식만 있음
        idx = left;
    } else return; // 이미 k가 제일 작으니 변동 없음

    //k가 아닌 작은 노드를 찾은 경우(min_heap 상태가 아닌 경우)
    if (A[idx] < A[k]) {
        swap(A[k], A[idx]); // 위치를 바꾼 다음
        swapCount++;
        if (swapCount == K) {
            cout << A[k] << " " << A[idx] << endl;
            for(int i = 1; i <= arrSize; i++) {
                cout << A[i] << " ";
            }
            cout << endl;
            return;
        }
        heapify(A, idx, N, K);  // 재귀적으로 수행(검토) -> 왼쪽 혹은 오른쪽 노드가, 그 노드의 자식값에 대해 heap 조건을 만족하는지
    }
}
// min heap >> 모든 부모 노드가 자식 노드보다 작은 상태
void build_min_heap(int A[], int N, int K){
    for (int i = N/2; i >= 1; i--) { // i는 배열의 인덱스
        heapify(A,i,N,K);
    }
}

void heap_sort(int A[], int N, int K){
    build_min_heap(A, N, K); // min heap 상태로 만들기
    for (int i = N; i > 1 ; i--) {
        swap(A[1], A[i]); // 루트노드와 마지막 노드를 스왑
        swapCount++;
        if (swapCount == K) {
            cout << A[1] << " " << A[i] << endl;
            for(int i = 1; i <= arrSize; i++) {
                cout << A[i] << " ";
            }
            cout << endl;
            return;
        }
        heapify(A, 1, i-1, K); // swap후에는 max_heap, min_heap이 깨지기 때문에 heapify(1)을 해줘야한다.
    }
    if(swapCount < K) {
        cout << "-1" << endl;
    }
}


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int N, K;
    cin >> N >> K; // N , K 입력
    arrSize = N;
    int A[N+1]; // 1 ~ N, N개의 정수를 저장하는 배열
    for (int i = 1; i < N+1; i++) { 
        cin >> A[i];
    }        
    heap_sort(A, N, K);
    return 0;
}
