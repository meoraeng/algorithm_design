#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

long long minApplications(int N, vector<int>& bacteriaLevels) {
    long long totalApplications = 0;

    // Iterate through patches from right to left
    for (int i = N - 1; i > 0; i--) {
        // Calculate the difference between current bacteria level and the previous patch
        int diff = bacteriaLevels[i] - bacteriaLevels[i - 1];

        // Calculate the minimum number of applications required for the current patch
        long long applications = max(0LL, (long long)ceil((double)diff / (N - i)));

        // Update remaining patches' bacteria levels
        for (int j = i; j < N; j++) {
            bacteriaLevels[j] -= applications;
        }

        // Increment total number of applications
        totalApplications += applications;
    }

    return totalApplications;
}

int main() {
    int N;
    cin >> N;

    vector<int> bacteriaLevels(N);
    for (int i = 0; i < N; i++) {
        cin >> bacteriaLevels[i];
    }

    // Output the result
    cout << minApplications(N, bacteriaLevels) << endl;

    return 0;
}
