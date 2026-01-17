#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>
#include <atcoder/modint>

using namespace std;
using mint = atcoder::modint998244353;

// p / q
struct fraction {
    unsigned long long p, q;
    fraction(const unsigned long long P, const unsigned long long Q) : p(P), q(Q) {}
    bool operator<(const fraction& other) const {
        return __uint128_t(p) * __uint128_t(other.q) < __uint128_t(other.p) * __uint128_t(q);
    }
};

int main() {
    int N, M, L;
    cin >> N >> M >> L;
    vector<int> A(N + 2);
    A[0] = 0;
    A[N + 1] = L;
    for (int i = 1; i <= N; ++i) {
        cin >> A[i];
    }

    assert(1 <= N && N <= 10'000);
    assert(1 <= M && M <= 400'000'000);
    assert(N+1 <= L && L <= 900'000'000);
    for (int i = 0; i < N+1; ++i) assert(A[i] < A[i+1]);

    vector<int> add_v(N + 1);  // 座標 A[i] < y < A[i+1] に追加するマシンの数
    // 二分探索
    double low = 0, high = 1.0 * L * L;
    while (true) {
        double mid = (low + high) / 2;  // M 回目に追加するときの I の減少量
        for (int i = 0; i < N + 1; ++i) {
            int low_k = -1, high_k = M + 1;
            while (high_k - low_k > 1) {
                int k = (low_k + high_k) / 2;  // k 個追加する
                int adj = (i != 0 && i != N) ? 1 : 0;
                double diff = pow(A[i + 1] - A[i], 2) /
                              (1.0 * (2 * k + 1 + adj) * (2 * k + 3 + adj));  // k 個から k+1 個にするときの I の減少量
                if (diff < mid) {
                    high_k = k;  // k は求めたい値と同じか大きい
                } else {
                    low_k = k;  // k は求めたい値よりも小さい
                }
            }
            add_v[i] = high_k;
        }

        long long tmp_sum = accumulate(add_v.begin(), add_v.end(), 0LL);
        if (M - N <= tmp_sum && tmp_sum <= M) {
            break;
        } else if (tmp_sum < M - N) {
            high = mid;
        } else {
            low = mid;
        }
    }
    // 貪欲法
    priority_queue<pair<fraction, int>> pq;
    for (int i = 0; i < N + 1; ++i) {
        int adj = (i != 0 && i != N) ? 1 : 0;
        pq.emplace(fraction(1LL * (A[i + 1] - A[i]) * (A[i + 1] - A[i]),
                            1LL * (2 * add_v[i] + 1 + adj) * (2 * add_v[i] + 3 + adj)),
                   i);
    }
    int add_sum = accumulate(add_v.begin(), add_v.end(), 0);  // 追加するマシン数の合計
    while (add_sum < M) {
        auto [diff, i] = pq.top();
        pq.pop();
        ++add_v[i];
        ++add_sum;
        int adj = (i != 0 && i != N) ? 1 : 0;
        pq.emplace(fraction(1LL * (A[i + 1] - A[i]) * (A[i + 1] - A[i]),
                            1LL * (2 * add_v[i] + 1 + adj) * (2 * add_v[i] + 3 + adj)),
                   i);
    }

    // 答えを計算する
    mint ans = 0;
    for (int i = 0; i < N + 1; ++i) {
        mint tmp_1 = mint(1) * (A[i + 1] - A[i]) * (A[i + 1] - A[i]);
        int adj = (i != 0 && i != N) ? 1 : 0;
        mint tmp_2 = mint(2) * (2 * add_v[i] + 1 + adj);
        ans += tmp_1 / tmp_2;
    }
    ans /= L;

    cout << ans.val() << '\n';
}
