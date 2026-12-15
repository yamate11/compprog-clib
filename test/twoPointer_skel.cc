#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long int;
using u64 = unsigned long long;
using pll = pair<ll, ll>;
// #include <atcoder/all>
// using namespace atcoder;
#define REP(i, a, b) for (ll i = (a); i < (b); i++)
#define REPrev(i, a, b) for (ll i = (a); i >= (b); i--)
#define ALL(coll) (coll).begin(), (coll).end()
#define REPOUT(i, a, b, exp, sep) REP(i, (a), (b)) cout << (exp) << (i + 1 == (b) ? "" : (sep)); cout << "\n"

// @@ !! LIM(debug random twoPointer)

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << setprecision(20);
  Random rand;

  {
    vector<ll> A{1, 5, 7, 12};
    vector<ll> B{13, 8, 2};
    ll l = 0, r = 0;
    auto cond = [&] -> bool { return A[l] + B[r] < 10; };
    ll ans = 0;
    auto func = [&] { ans += ssize(B) - r; };
    tp_run_until(ssize(A) - 1, ssize(B) - 1, l, r, cond, func, tp_dummyf_void, tp_dummyf_void);
    assert(ans == 4);

    l = 0; r = 0;
    auto cond2 = [&] -> bool { return A[l] + B[r] >= 10; };
    ll ans2 = 0;
    ll r_sat;
    auto func2 = [&] { ans2 += r_sat + 1; };
    auto comp_val = [&] { return r; };
    tp_run_while(ssize(A) - 1, ssize(B) - 1, l, r, cond2, func2, tp_dummyf_void, tp_dummyf_void,
                 r_sat, comp_val);
    assert(ans2 == 8);
  }



  cerr << "ok\n";

  return 0;
}
