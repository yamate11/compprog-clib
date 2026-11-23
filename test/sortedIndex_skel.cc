#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long int;
using u64 = unsigned long long;
using pll = pair<ll, ll>;
#define REP(i, a, b) for (ll i = (a); i < (b); i++)
#define REPrev(i, a, b) for (ll i = (a); i >= (b); i--)
#define ALL(coll) (coll).begin(), (coll).end()
#define REPOUT(i, a, b, exp, sep) REP(i, (a), (b)) cout << (exp) << (i + 1 == (b) ? "" : (sep)); cout << "\n"

// @@ !! LIM(debug random sortedIndex)

using pll = pair<ll, ll>;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << setprecision(20);

  {
    vector<ll> vec1{10, 5, 7, 1, 20, 3};
    auto ord2idx_a = sortedIndex(vec1);
    vector<ll> exp_a{3, 5, 1, 2, 0, 4};
    assert(ord2idx_a == exp_a);
    auto ord2idx_b = sortedIndex(vec1, greater<ll>());
    vector<ll> exp_b{4, 0, 2, 1, 5, 3};
    assert(ord2idx_b == exp_b);
    auto [ord2idx_c, idx2ord_c] = sortedIndex2(vec1);
    assert(ord2idx_c == exp_a);
    vector<ll> exp_cio{4, 2, 3, 0, 5, 1};
    assert(idx2ord_c == exp_cio);
    auto [ord2idx_d, idx2ord_d] = sortedIndex2(vec1, greater<ll>());
    assert(ord2idx_d == exp_b);
    vector<ll> exp_dio{1, 3, 2, 5, 0, 4};
    assert(idx2ord_d == exp_dio);
  }
  {
    deque<ll> vec1{10, 5, 7, 1, 20, 3};
    auto ord2idx_a = sortedIndex(vec1);
    vector<ll> exp_a{3, 5, 1, 2, 0, 4};
    assert(ord2idx_a == exp_a);
    auto ord2idx_b = sortedIndex(vec1, greater<ll>());
    vector<ll> exp_b{4, 0, 2, 1, 5, 3};
    assert(ord2idx_b == exp_b);
    auto [ord2idx_c, idx2ord_c] = sortedIndex2(vec1);
    assert(ord2idx_c == exp_a);
    vector<ll> exp_cio{4, 2, 3, 0, 5, 1};
    assert(idx2ord_c == exp_cio);
    auto [ord2idx_d, idx2ord_d] = sortedIndex2(vec1, greater<ll>());
    assert(ord2idx_d == exp_b);
    vector<ll> exp_dio{1, 3, 2, 5, 0, 4};
    assert(idx2ord_d == exp_dio);
  }

  {
    vector<ll> vec1{10, 5, 7, 1, 20, 3};
    auto ord2idx_a = sortedIndex<int>(vec1);
    vector<int> exp_a{3, 5, 1, 2, 0, 4};
    assert(ord2idx_a == exp_a);
  }
  {
    vector<int> vec1{10, 5, 7, 1, 20, 3};
    auto ord2idx_a = sortedIndex<ll>(vec1);
    vector<ll> exp_a{3, 5, 1, 2, 0, 4};
    assert(ord2idx_a == exp_a);
  }

  {
    vector<pll> vec1({{7, 3}, {7, 2}, {3, 0}, {4, 4}, {7, 10}, {1, 5}, {3, 2}});
    auto compare = [&](pll x, pll y) -> bool {
      auto [x1, x2] = x;
      auto [y1, y2] = y;
      if (x1 != y1) return x1 < y1;
      else          return x2 > y2;
    };
    auto p = sortedIndex(vec1, compare);
    for (size_t i = 0; i < vec1.size() - 1; i++) {
      assert(not compare(vec1[p[i + 1]], vec1[p[i]]));
    }
  }
           
  {
    vector<ll> vec{5, 10, 1, 2, 2, 2};
    auto [ord1, inv1] = sortedIndex2CFAI(ssize(vec), [&](ll i, ll j) -> bool {
      if (vec[i] != vec[j]) return vec[i] > vec[j];
      return i < j;
    });
    auto [ord2, inv2] = sortedIndex2CFAI<int>(ssize(vec), [&](int i, int j) -> bool {
      if (vec[i] != vec[j]) return vec[i] > vec[j];
      return i > j;
    });
    auto ord3 = sortedIndexCFAI(ssize(vec), [&](int i, int j) -> bool {
      if (vec[i] != vec[j]) return vec[i] < vec[j];
      return i < j;
    });
    assert(ord1 == (vector<ll>{1, 0, 3, 4, 5, 2}));
    assert(ord2 == (vector<int>{1, 0, 5, 4, 3, 2}));
    assert(ord3 == (vector<ll>{2, 3, 4, 5, 0, 1}));
    assert(inv1 == (vector<ll>{1, 0, 5, 2, 3, 4}));
    assert(inv2 == (vector<int>{1, 0, 5, 4, 3, 2}));
  }

  { // stability
    // From an experiment, std::sort in gcc does not seem to be stable when the size >= 32.
    ll _rep = 100;
    Random myrand;
    REP(_r, 0, _rep) {
      ll sz = myrand.range(32, 64);
      vector<ll> A(sz);
      REP(i, 0, sz) A[i] = myrand.range(0, 2);

      {
        auto o2i = sortedIndex(A);
        REP(o, 0, sz - 1) {
          assert(A[o2i[o]] <= A[o2i[o + 1]]);
          if (A[o2i[o]] == A[o2i[o + 1]]) assert(o2i[o] < o2i[o + 1]);
        }
      }
      // the following may fail in very unfortunate cases....
      // I placed the code here to ensure that sz is big enough.
      auto f = [&]() -> void {
        auto o2i = sortedIndex<ll, false>(A);
        REP(o, 0, sz - 1) {
          if (A[o2i[o]] == A[o2i[o + 1]] and o2i[o] > o2i[o + 1]) return;
        }
        DLOGK(A);
        DLOGK(o2i);
        assert(0);
      };
      f();
    }
  }

  cerr << "ok" << endl;
}
