#include <iostream>
using namespace std;

// 피보나치 수열을 저장할 배열, 초기값으로 0, 1을 설정
long long fiboarr[50] = {0, 1,};

// 재귀적으로 피보나치 수를 계산하는 함수입니다.
long long fibo(int N) {
    // 이미 계산된 값이라면 해당 값을 반환
    if (N == 0 || N == 1)
        return fiboarr[N];
    // 아직 계산되지 않은 값이라면, 재귀적으로 계산하여 배열에 저장하고 반환합니다.
    else if (fiboarr[N] == 0)
        fiboarr[N] = fibo(N - 1) + fibo(N - 2);
    return fiboarr[N];
}

int main() {
    int T;
    cin >> T; // 테스트 케이스의 개수를 입력받습니다.
    int tmp;
    for (int i = 0; i < T; i++) {
        cin >> tmp; // 각 테스트 케이스의 입력값을 받습니다.
        if (tmp == 0)
            cout << "1 0" << '\n'; // 입력값이 0이면 0번째와 1번째 피보나치 수열 값은 각각 1, 0입니다.
        else
            cout << fibo(tmp - 1) << ' ' << fibo(tmp) << '\n'; // 그렇지 않은 경우 해당 피보나치 수열 값을 출력합니다.
    }
    return 0;
}
