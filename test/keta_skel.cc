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

// @@ !! LIM(debug keta mod digit power)

void tdpc_e() {  // https://atcoder.jp/contests/tdpc/tasks/tdpc_number
  using Fp = FpA;
  
  auto solve = [&](ll D, const string& N) -> Fp {
    constexpr int dimsize = 1;
    using S = Fp;
    using SS = Fp;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
    using state_tp = array<ll, dimsize>;
    auto trans = [&](ll d, bool az, state_tp state) -> state_tp {
      auto [k] = state;
      return {(k + d) % D};
    };
    auto val_update = [&](SS old_val, S old_num, ll d, state_tp state) -> SS {
      // auto [k] = state;
      return 0;
    };
    auto is_acc = [&](state_tp state) -> bool {
      auto [k] = state;
      return k == 0;
    };
#pragma GCC diagnostic pop
    ketaDP<S, SS, dimsize, false, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(10, {D}, {0}, trans, val_update, is_acc);
    auto vals = kdp.run(N);
    return vals.num;
  };

  assert(solve(3, "100") == 33);
  assert(solve(7, "123456789012345678901234567890") == 468357804);
}

void joi2012yo_f() {  // https://atcoder.jp/contests/joi2012yo/tasks/joi2012yo_f
  using Fp = FpG<10000, ll>;

  auto solve = [&](const string& A, const string& B, ll M) -> Fp {
    constexpr int dimsize = 3;
    using S = Fp;
    using SS = Fp;

    const ll FIRST = 0;
    const ll UP = 1;
    const ll DOWN = 2;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
    using state_tp = array<ll, dimsize>;
    auto trans = [&](ll d, bool az, state_tp state) -> state_tp {
      auto [k, tp, m] = state;

      array<ll, 3> bot{10, 3, M};
      if (az) return {d, FIRST, d % M};
      else {
        ll new_m = (m * 10 + d) % M;
        if (tp == FIRST) {
          if (d > k) return {d, UP, new_m};
          else if (d < k) return {d, DOWN, new_m};
          else return bot;
        }else if (tp == UP) {
          if (d < k) return {d, DOWN, new_m};
          else return bot;
        }else if (tp == DOWN) {
          if (d > k) return {d, UP, new_m};
          else return bot;
        }else assert(0);
      }
    };
    auto val_update = [&](SS old_val, S old_num, ll d, state_tp state) -> SS {
      // auto [k, tp, m] = state;
      return 0;
    };
    auto is_acc = [&](state_tp state) -> bool {
      auto [k, tp, m] = state;
      return m == 0;
    };
#pragma GCC diagnostic pop

    ketaDP<S, SS, dimsize, false, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(10, {10, 3, M}, {0, FIRST, 0}, trans, val_update, is_acc);
    Fp vB = kdp.run(B).num;
    Fp vA = kdp.run(keta_util::string_dec(A)).num;
    return vB - vA;
  };

  assert(solve("100", "200", 5) == 13);
  assert(solve("6", "1234567", 3) == 246);
  
#if 0
  digit_util du(10);
  auto naive = [&](ll x, ll M) -> ll {
    auto check = [&](ll m) -> bool {
      string s = du.to_string(m);
      for (ll i = 0; i + 1 < ssize(s); i++) {
        if (s[i] == s[i + 1]) return false;
      }
      for (ll i = 0; i + 2 < ssize(s); i ++) {
        if (s[i] > s[i + 1] and s[i + 1] > s[i + 2]) return false;
        if (s[i] < s[i + 1] and s[i + 1] < s[i + 2]) return false;
      }
      return true;
    };
    ll cnt = 0;
    for (ll i = M; i <= x; i+= M) {
      if (check(i)) cnt++;
    }
    return cnt % 10000;
  };
  
  ll M = 2;
  REP(x, 1, 1000) {
    DLOGKL("---", x);
    ll a = solve("1", du.to_string(x), M);
    ll b = naive(x, M);
    if (a != b) {
      cerr << "mismatch " << x << " " << a << " " << b << endl;
      return ;
    }
  }
#endif

}

void abc235_f() {
  using Fp = FpB;

  auto solve = [&](const string& N, ll M, const vector<ll>& C) -> Fp {
    constexpr int dimsize = 1;
    using S = Fp;
    using SS = Fp;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
    using state_tp = array<ll, dimsize>;
    vector<ll> revC(10, -1LL);
    REP(i, 0, M) revC[C[i]] = i;
    auto trans = [&](ll d, bool az, state_tp state) -> state_tp {
      auto [x] = state;
      ll i = revC[d];
      ll new_x = i >= 0 ? (x | (1LL << i)) : x;
      return {new_x};
    };
    auto val_update = [&](SS old_val, S old_num, ll d, state_tp state) -> SS {
      // auto [x] = state;
      return 10 * old_val + d * old_num;
    };
    auto is_acc = [&](state_tp state) -> bool {
      auto [x] = state;
      return x == (1LL << M) - 1;
    };
#pragma GCC diagnostic pop

    ketaDP<S, SS, dimsize, false, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(10, {1LL << M}, {0}, trans, val_update, is_acc);
    auto vals = kdp.run(N);
    return vals.val;
  };

  cerr << solve("104", 2, vector<ll>{0, 1}) << endl; // 520
  cerr << solve("999", 4, vector<ll>{1, 2, 3, 4}) << endl; // 0
  cerr << solve("1234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890", 5, vector<ll>{0, 2, 4, 6, 8}) << endl; // 397365274

}

void abc208_e_exp() {

  auto solve = [&](const string& N, ll K) -> ll {
    constexpr int dimsize = 5;
    using S = ll;
    using SS = ll;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
    using state_tp = array<ll, dimsize>;

    ll limT = K;
    auto g = [&](ll x) -> pair<vector<ll>, ll> {
      vector<ll> vec;
      ll y = 1;
      while (true) {
        vec.push_back(y);
        y *= x;
        if (y > limT) break;
      }
      ll len = ssize(vec);
      return {move(vec), len};
    };
    auto [pow2, lim2] = g(2);
    auto [pow3, lim3] = g(3);
    auto [pow5, lim5] = g(5);
    auto [pow7, lim7] = g(7);

    auto trans = [&](ll d, bool az, state_tp state) -> state_tp {
      auto [zero, r2, r3, r5, r7] = state;

      auto sub = [&](ll a2, ll a3, ll a5, ll a7) -> state_tp {
        state_tp ret{};
        if (r2 + a2 >= lim2) return {0, lim2, 0, 0, 0};
        if (r3 + a3 >= lim3) return {0, lim2, 0, 0, 0};
        if (r5 + a5 >= lim5) return {0, lim2, 0, 0, 0};
        if (r7 + a7 >= lim7) return {0, lim2, 0, 0, 0};
        return {0, r2 + a2, r3 + a3, r5 + a5, r7 + a7};
      };

      if (zero == 1) return {1, 0, 0, 0, 0};
      else if (d == 0) return {1, 0, 0, 0, 0};
      else if (d == 1) return state;
      else if (d == 2) return sub(1, 0, 0, 0);
      else if (d == 3) return sub(0, 1, 0, 0);
      else if (d == 4) return sub(2, 0, 0, 0);
      else if (d == 5) return sub(0, 0, 1, 0);
      else if (d == 6) return sub(1, 1, 0, 0);
      else if (d == 7) return sub(0, 0, 0, 1);
      else if (d == 8) return sub(3, 0, 0, 0);
      else if (d == 9) return sub(0, 2, 0, 0);
    };
    auto val_update = [&](SS old_val, S old_num, ll d, state_tp state) -> SS {
      return 0;
    };
    auto is_acc = [&](state_tp state) -> bool {
      auto [zero, r2, r3, r5, r7] = state;
      if (zero == 1) return true;
      ll p = 1;
      if (__builtin_mul_overflow(p, pow2[r2], &p)) return false;
      if (__builtin_mul_overflow(p, pow3[r3], &p)) return false;
      if (__builtin_mul_overflow(p, pow5[r5], &p)) return false;
      if (__builtin_mul_overflow(p, pow7[r7], &p)) return false;
      return p <= limT;
    };
#pragma GCC diagnostic pop

    ketaDP<S, SS, dimsize, false, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(10, {2, lim2, lim3, lim5, lim7}, {0, 0, 0, 0, 0}, trans, val_update, is_acc);
    return kdp.run(N).num;
  };

  cout << solve("13", 2) << endl;
  cout << solve("100", 80) << endl;
  cout << solve("1000000000000000000", 1000000000) << endl;


}


void string_util() {
  string s01 = "305"; keta_util::string_dec_self(s01); assert(s01 == "304");
  string s02 = "1026"; keta_util::string_inc_self(s02); assert(s02 == "1027");
  assert(keta_util::string_dec("1") == "0");
  assert(keta_util::string_inc("0") == "1");
  assert(keta_util::string_dec("100") == "99");
  assert(keta_util::string_inc("99") == "100");
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << setprecision(20);

  string_util();
  tdpc_e();
  joi2012yo_f();
  abc235_f();
  abc208_e_exp();
  
  cerr << "ok" << endl;
  return 0;
}

