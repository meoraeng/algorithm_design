#define _CRT_SECURE_NO_WARNINGS
#include <cstring>
#include <vector>
#include <iostream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <cstdio>
#include <string>
#include <deque>

using namespace std;

int N;
int miro[101][101];
int check[101][101];
vector<int> number;
int dx[4] = { 1,0,-1,0 };
int dy[4] = { 0,1,0,-1 };
typedef struct qu {
	int x;
	int y;
}qu;

int bfs(int low, int high) {
	queue<qu> q;
	if (number[low] <= miro[1][1] && number[high] >= miro[1][1]) {
		q.push({ 1,1 });
		check[1][1] = 1;
	}
	while (!q.empty()) {
		int x = q.front().x;
		int y = q.front().y;
		q.pop();
		if (x == N && y == N) break;
		for (int i = 0; i < 4; i++) {
			int xx = x + dx[i];
			int yy = y + dy[i];
			if (xx >= 1 && yy >= 1 && xx <= N && yy <= N) {
				if (check[xx][yy] == 0 && number[low] <= miro[xx][yy] && number[high] >= miro[xx][yy]) {
					check[xx][yy] = 1;
					q.push({ xx,yy });
				}
			}
		}
	}
	if (check[N][N] == 1) {
		return 1;
	}
	else {
		return 2;
	}
}

void solve() {
	sort(number.begin(), number.end());
	number.erase(unique(number.begin(), number.end()), number.end());
	int low = 0;
	int high = 0;
	int result = 9876;
	while (low < number.size()) {
		memset(check, 0, sizeof(check));
		int ans = bfs(low, high);
		if (ans == 1) {
			result = min(result, number[high] - number[low]);
			low++;
		}
		else {
			if (high < number.size() - 1) high++;
			else break;
		}
	}
	cout << result;
}

int main() {
	cin.tie(0);
	cout.tie(0);
	cin >> N;
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {
			cin >> miro[i][j];
			number.push_back(miro[i][j]);
		}
	}
	solve();
	return 0;
}