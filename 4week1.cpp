#include <iostream>
using namespace std;

void heapify(int A[], int k, int n, int K, int &count) {
    int left = 2 * k;
    int right = 2 * k + 1;
    int smaller = k;

    if (left <= n && A[left] < A[smaller]) {
        smaller = left;
    }
    if (right <= n && A[right] < A[smaller]) {
        smaller = right;
    }

    if (smaller != k && smaller <= n) {
        swap(A[k], A[smaller]);
        count++;
        if (count == K) {
            cout <<  A[k] << " " << A[smaller] << endl;
            for (int i = 1; i <= n; i++) {
                cout << A[i] << " ";
            }
            cout << endl;
        }
        if (count < K) {
            heapify(A, smaller, n, K, count);
        }
    }    
}

void build_min_heap(int A[], int n, int K, int &count) {
    for (int i = n / 2; i >= 1; --i) {
        heapify(A, i, n, K, count);
        if (count >= K) {
            break;
        }
    }
}

void heap_sort(int A[], int n, int K) {
    int count = 0;
    build_min_heap(A, n, K, count);
    for (int i = n; i >= 2 && count < K; --i) {
        swap(A[1], A[i]);
        count++;
        if (count == K) {
            cout << A[1] << " " << A[i] << endl;
            for (int j = 1; j <= n; j++) {
                cout << A[j] << " ";
            }
            cout << endl;
        }else if(count < K){
            cout << "-1" << endl;
            return;
        }
        heapify(A, 1, i-1, K, count);
    }
}

int main () {
    int N, K;
    cin >> N;
    cin >> K;

    int A[N+1];
    for(int i=1; i<=N; i++){
        cin >> A[i];
    }
    
    heap_sort(A, N, K);

    return 0; 
}