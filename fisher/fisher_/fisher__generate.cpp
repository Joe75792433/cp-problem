#include <bits/stdc++.h>
using namespace std;

const int N_MAX = 10'000;
const int M_MAX = 400'000'000;
const int L_MAX = 900'000'000;

// ランダム
void gen_random() {
    mt19937 g(random_device{}());
    uniform_int_distribution<int> dist_N(N_MAX-5, N_MAX);
    int N = dist_N(g);
    N = 107;
    uniform_int_distribution<int> dist_M(M_MAX-5, M_MAX);
    //uniform_int_distribution<int> dist_M(1, N-2);
    int M = dist_M(g);
    M = 108 * 999'999 + 107;
    uniform_int_distribution<int> dist_L(N+1, L_MAX);
    int L = dist_L(g);
    vector<int> A;
    A = vector<int>(N+1, 2'000'001);
    A[0] = 2'000'000; A[N] = 2'000'000;
    vector<int> cum(N+1);
    inclusive_scan(A.begin(), A.end(), cum.begin());
    A = cum;
    L = A[N];

    cout << N << ' ' << M << ' ' << L << '\n';
    for (int i = 0; i < N; ++i) cout << A[i] << " \n"[i == N-1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    gen_random();
}
