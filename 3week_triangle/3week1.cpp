#include <iostream>

using namespace std;

// 회전
void rotate(int A[][10], int N) {
    int tmp[10][10];

    for (int i = 0; i < N; ++i) {
        for (int j = i; j < N; ++j) {
            tmp[N - i - 1][j - i] = A[j][i];
        }
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            A[i][j] = tmp[i][j];
        }
    }
}
// AB 차이 계산
int calculator(int A[][10], int B[][10], int N) {
    int cnt = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = i; j < N; ++j) {
            if (A[j][i] != B[j][i]) {
                cnt++;
            }
        }
    }

    return cnt;
}

int main() {
    int N;
    cin >> N;

    int A[10][10] = {0};
    int B[10][10] = {0};

    // A 삼각형 입력
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            cin >> A[i][j];
        }
    }

    // B 삼각형
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            cin >> B[i][j];
        }
    }

    int MIN = 1000000000; // 매우 큰 값 설정

    // 회전한 삼각형과 B의 차 구하기
    for (int k = 0; k < 3; ++k) {
        MIN = min(MIN, calculator(A, B, N));
        rotate(A, N);
    }

    // 대칭한 삼각형 값 구하기
    int symmetry[10][10] = {0};
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= i; ++j) {
            symmetry[i][i - j] = A[i][j];
        }
    }

    // 대칭한 삼각형과 B의 차 구하기
    for (int k = 0; k < 3; ++k) {
        MIN = min(MIN, calculator(symmetry, B, N));
        rotate(symmetry, N);
    }

    cout << MIN << endl;

    return 0;
}
