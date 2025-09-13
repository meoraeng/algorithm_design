#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;


int N;
long long T;

struct Node {
    long long M;
    long long P;
    long long R;
    Node() {
        M = 0LL;
        P = 0LL;
        R = 0LL;
    }
    bool operator < (const Node& rhs) const {
        return R * rhs.P < rhs.R * P; // R/P가 작은 것을 우선
    }
};

Node arr[111111];
long long dp[55][111111];

long long path(int idx, long long time) {
    if (idx == N) return 0LL; // 다 봄

    long long& ret = dp[idx][(int)time];
    if (ret != -1) return ret;

    ret = path(idx + 1, time); // 이번 거 안 해봄
    if (time + arr[idx].R <= T) // 이번 거 해보기
        ret = max(ret, arr[idx].M - (time + arr[idx].R) * arr[idx].P + path(idx + 1, time + arr[idx].R));

    return ret;
}

int main() {
    ios_base::sync_with_stdio(false); 
    cout.tie(NULL); 
    cin.tie(NULL);

    cin >> N >> T;

    for (int i = 0; i < N; ++i) cin >> arr[i].M;
    for (int i = 0; i < N; ++i) cin >> arr[i].P;
    for (int i = 0; i < N; ++i) cin >> arr[i].R;

    sort(arr, arr + N);
    memset(dp, -1, sizeof(dp));
    cout << path(0, 0LL) << '\n';

    return 0;
}
