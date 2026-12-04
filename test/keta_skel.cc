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

// @@ !! LIM(debug forall keta mod digit power)

void tdpc_e() {  // https://atcoder.jp/contests/tdpc/tasks/tdpc_number
  using Fp = FpA;
  
  auto solve = [&](ll D, const string& N) -> Fp {
    constexpr int dimsize = 1;
    using S = Fp;
    using SS = Fp;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
    using state_tp = array<ll, dimsize>;
    auto trans = [&](state_tp state, bool az, ll d) -> state_tp {
      auto [k] = state;
      return {(k + d) % D};
    };
    auto val_update = [&](state_tp state, SS old_val, S old_num, bool az, ll d) -> SS {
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
    auto trans = [&](state_tp state, bool az, ll d) -> state_tp {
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
    auto val_update = [&](state_tp state, SS old_val, S old_num, bool az, ll d) -> SS {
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
    auto trans = [&](state_tp state, bool az, ll d) -> state_tp {
      auto [x] = state;
      ll i = revC[d];
      ll new_x = i >= 0 ? (x | (1LL << i)) : x;
      return {new_x};
    };
    auto val_update = [&](state_tp state, SS old_val, S old_num, bool az, ll d) -> SS {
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

  assert(solve("104", 2, vector<ll>{0, 1}) == 520);
  assert(solve("999", 4, vector<ll>{1, 2, 3, 4}) == 0);
  assert(solve("1234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890", 5, vector<ll>{0, 2, 4, 6, 8}) == 397365274);

}

void abc208_e_exp() {  // https://atcoder.jp/contests/abc208/tasks/abc208_e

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

    auto trans = [&](state_tp state, bool az, ll d) -> state_tp {
      auto [cont, r2, r3, r5, r7] = state;

      auto sub = [&](ll a2, ll a3, ll a5, ll a7) -> state_tp {
        if (r2 + a2 >= lim2) return {2, 0, 0, 0, 0};
        if (r3 + a3 >= lim3) return {2, 0, 0, 0, 0};
        if (r5 + a5 >= lim5) return {2, 0, 0, 0, 0};
        if (r7 + a7 >= lim7) return {2, 0, 0, 0, 0};
        return {0, r2 + a2, r3 + a3, r5 + a5, r7 + a7};
      };

      state_tp ret;
      if (cont == 1) ret = {1, 0, 0, 0, 0};
      else if (cont == 2) {
        if (d == 0) ret = {1, 0, 0, 0, 0};
        else        ret = {2, 0, 0, 0, 0};
      }else if (cont == 0) {
        if      (d == 0) ret = {1, 0, 0, 0, 0};
        else if (d == 1) ret = sub(0, 0, 0, 0);
        else if (d == 2) ret = sub(1, 0, 0, 0);
        else if (d == 3) ret = sub(0, 1, 0, 0);
        else if (d == 4) ret = sub(2, 0, 0, 0);
        else if (d == 5) ret = sub(0, 0, 1, 0);
        else if (d == 6) ret = sub(1, 1, 0, 0);
        else if (d == 7) ret = sub(0, 0, 0, 1);
        else if (d == 8) ret = sub(3, 0, 0, 0);
        else if (d == 9) ret = sub(0, 2, 0, 0);
        else assert(0);
      }
      return ret;
    };
    auto val_update = [&](state_tp state, SS old_val, S old_num, bool az, ll d) -> SS {
      return 0;
    };
    auto is_acc = [&](state_tp state) -> bool {
      auto [cont, r2, r3, r5, r7] = state;
      if (cont == 2) return false;
      if (cont == 1) return true;
      ll p = 1;
      if (__builtin_mul_overflow(p, pow2[r2], &p)) return false;
      if (__builtin_mul_overflow(p, pow3[r3], &p)) return false;
      if (__builtin_mul_overflow(p, pow5[r5], &p)) return false;
      if (__builtin_mul_overflow(p, pow7[r7], &p)) return false;
      bool ret = p <= limT;
      return ret;
    };
#pragma GCC diagnostic pop

    ketaDP<S, SS, dimsize, false, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(10, {3, lim2, lim3, lim5, lim7}, {0, 0, 0, 0, 0}, trans, val_update, is_acc);
    return kdp.run(N).num;
  };

  // SET_DEBUG_LEVEL(4);
  assert(solve("13", 2) == 5);
  // SET_DEBUG_LEVEL(1);
  assert(solve("100", 80) == 99);
#if not DEBUG
  assert(solve("1000000000000000000", 1000000000) == 841103275147365677);
#endif

}

void abc208_e_otf() {  // https://atcoder.jp/contests/abc208/tasks/abc208_e

  auto solve = [&](const string& N, ll K) -> ll {
    constexpr int dimsize = 1;
    using S = ll;
    using SS = ll;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
    using state_tp = array<ll, dimsize>;

    auto trans = [&](state_tp state, bool az, ll d) -> state_tp {
      auto [k] = state;
      if (d * k <= K) return {d * k};
      else return {K + 1};
    };
    auto val_update = [&](state_tp state, SS old_val, S old_num, bool az, ll d) -> SS {
      return 0;
    };
    auto is_acc = [&](state_tp state) -> bool {
      auto [k] = state;
      return k <= K;
    };
#pragma GCC diagnostic pop

    ketaDP<S, SS, dimsize, true, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(10, {K + 2}, {1}, trans, val_update, is_acc);
    return kdp.run(N).num;
  };

  // SET_DEBUG_LEVEL(4);
  // SET_DEBUG_LEVEL(1);
  assert(solve("13", 2) == 5);
  assert(solve("100", 80) == 99);
#if not DEBUG
  assert(solve("1000000000000000000", 1000000000) == 841103275147365677);
#endif
}

void abc029_d() {
  using S = ll;
  using SS = S;
  auto solve = [&](const string& N) -> S {
    int base = 10;
    constexpr int dimsize = 1;
    using state_tp = array<ll, dimsize>;
    state_tp dims{1};
    state_tp init_state{0};
    constexpr bool state_dynamic = false;

    auto trans = [&]([[maybe_unused]] state_tp state, 
                     [[maybe_unused]] bool az, 
                     [[maybe_unused]] ll d) -> state_tp {
      return state;
    };
    auto val_update = [&](
                          [[maybe_unused]] state_tp state,
                          [[maybe_unused]] SS old_val, 
                          [[maybe_unused]] S old_num, 
                          [[maybe_unused]] bool az, 
                          [[maybe_unused]] ll d
                          ) -> SS {
      ll ret = old_val;
      if (d == 1) ret += old_num;
      return ret;
    };
    auto is_acc = [&]([[maybe_unused]] state_tp state) -> bool {
      return true;
    };
    ketaDP<S, SS, dimsize, state_dynamic, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(base, dims, init_state, trans, val_update, is_acc);
    auto vals = kdp.run(N);
    return vals.val;
  };
  assert(solve("12") == 5);
  assert(solve("345") == 175);
  assert(solve("999999999") == 900000000);
}

void arc127_a() {  // https://atcoder.jp/contests/arc127/tasks/arc127_a
  int base = 10;                // @@@ or 2 or whatever
  constexpr bool state_dynamic = false;   // @@@ or true if you have sparce states
  constexpr int dimsize = 1;
  using state_tp = array<ll, dimsize>;
  state_tp dims{2};           // size for each dimension
  state_tp init_state{1};     // initial state
  using S = ll;                // type for calculation;  typically Fp or ll
  using SS = S;                 // @@@ or array<S, 3> or whatever

  auto solve = [&](const string& N) -> S {
    auto trans = [&]([[maybe_unused]] state_tp state, 
                     [[maybe_unused]] bool az, 
                     [[maybe_unused]] ll d) -> state_tp {
      auto [x] = state;
      if (x == 1 and d == 1) return {1};
      else return {0};
    };
    auto val_update = [&](
                          [[maybe_unused]] state_tp state,
                          [[maybe_unused]] SS old_val, 
                          [[maybe_unused]] S old_num, 
                          [[maybe_unused]] bool az, 
                          [[maybe_unused]] ll d
                          ) -> SS {
      auto [x] = state;
      if (x == 1 and d == 1) return old_val + old_num;
      else return old_val;
    };
    auto is_acc = [&]([[maybe_unused]] state_tp state) -> bool {
      return true;
    };
    ketaDP<S, SS, dimsize, state_dynamic, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(base, dims, init_state, trans, val_update, is_acc);
    auto vals = kdp.run(N);
    return vals.val;
  };
  
  assert(solve("11") == 4);
  assert(solve("120") == 44);
  assert(solve("987654321") == 123456789);

}

void awc0200_m() { // https://atcoder.jp/contests/awc0200/tasks/awc0200_m
  using Fp = FpA;
  int base = 10;
  constexpr bool state_dynamic = false;
  constexpr int dimsize = 1;
  using state_tp = array<ll, dimsize>;
  state_tp dims{10};
  state_tp init_state{0};
  using S = Fp;
  using SS = array<S, 3>;

  auto solve = [&](const string& N, ll D) -> S {

    auto exp_single = [&](const string& seq) -> tuple<state_tp, SS, bool> {
      ll sz = ssize(seq);
      ll f = 0;
      REP(i, 0, sz) REP(j, i + 1, sz + 1) {
        ll len = j - i;
        string s = seq.substr(i, len);
        ll p = 0;
        while (p < len and s[p] == '0') p++;
        if (p == len) {
          // DLOGK(seq, s, i, j);
          f++;
        }
        else {
          if (FORALL(k, p, len - 1, abs(s[k] - s[k + 1]) <= D)) {
            // DLOGK(seq, s, i, j);
            f++;
          }
        }
      }
      ll g;
      {
        ll p = sz - 1;
        while (p - 1 >= 0 and abs(seq[p - 1] - seq[p]) <= D) p--;
        while (p - 1 >= 0 and seq[p - 1] == '0') p--;
        g = sz - p;
      }
      ll h;
      {
        ll p = sz;
        while (p - 1 >= 0 and seq[p - 1] == '0') p--;
        h = sz - p;
      }
      return {{seq.back() - '0'}, {f, g, h}, true};
    };

    auto trans = [&]([[maybe_unused]] state_tp state, 
                     [[maybe_unused]] bool az, 
                     [[maybe_unused]] ll d) -> state_tp {
      return {d};
    };
    auto val_update = [&](
                          [[maybe_unused]] state_tp state,
                          [[maybe_unused]] SS old_val, 
                          [[maybe_unused]] S old_num, 
                          [[maybe_unused]] bool az,
                          [[maybe_unused]] ll d
                          ) -> SS {
      auto [x] = state; 
      auto [old_f, old_g, old_h] = old_val;
      Fp f, g;
      if (az) {
        f = 1;
        g = 1;
      }else {
        if (abs(x - d) <= D) {
          f = old_f + old_g + old_num;
          g = old_g + old_num;
        }else {
          f = old_f + old_h + old_num;
          g = old_h + old_num;
        }
      }
      Fp h = d == 0 ? old_h + old_num : Fp(0);
      return {f, g, h};
    };
    auto is_acc = [&]([[maybe_unused]] state_tp state) -> bool {
      return true;
    };
    ketaDP<S, SS, dimsize, state_dynamic, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(base, dims, init_state, trans, val_update, is_acc);

    // kdp.cmp_single(200, exp_single);

    auto vals = kdp.run(N);
    auto [f, g, h] = vals.val;
    return f;
  };
  // solve("101", 0);

  cout << solve("20", 1) << " " << 34 << endl;
  cout << solve("101", 0) << " " << 206 << endl;
  cout << solve("3141592653589793238462643383279", 2) << " " << 584892474 << endl;
  cout << solve("12345678901234567890123456789012345678901234567890123456789012345678901234567890", 4) << " " << 940477512 << endl;
  cout << solve("1", 9) << " " << 1 << endl;

}


/* template

  int base = 10;                // @@@ or 2 or whatever
  constexpr bool state_dynamic = false;   // @@@ or true if you have sparce states
  constexpr int dimsize = @@@;
  using state_tp = array<ll, dimsize>;
  state_tp dims{@@@};           // size for each dimension
  state_tp init_state{@@@};     // initial state
  using S = @@@;                // type for calculation;  typically Fp or ll
  using SS = S;                 // @@@ or array<S, 3> or whatever

  auto solve = [&](const string& N, @@@) -> S {
    auto trans = [&]([[maybe_unused]] state_tp state,
                     [[maybe_unused]] bool az, 
                     [[maybe_unused]] ll d) -> state_tp {
      auto [@@@] = state;

      @@@
      
    };
    auto val_update = [&]([[maybe_unused]] state_tp state,
                          [[maybe_unused]] SS old_val, 
                          [[maybe_unused]] S old_num, 
                          [[maybe_unused]] bool az,
                          [[maybe_unused]] ll d) -> SS {
      auto [@@@] = state; 

      @@@
    };
    auto is_acc = [&]([[maybe_unused]] state_tp state) -> bool {
      auto [@@@] = state;

      @@@
    };
    ketaDP<S, SS, dimsize, state_dynamic, decltype(trans), decltype(val_update), decltype(is_acc)>
      kdp(base, dims, init_state, trans, val_update, is_acc);
    auto vals = kdp.run(N);
    return vals.num; // @@@ or vals.val or whatever
  };
*/

void string_util() {
  string s01 = "305"; keta_util::string_dec_self(s01); assert(s01 == "304");
  string s02 = "1026"; keta_util::string_inc_self(s02); assert(s02 == "1027");
  assert(keta_util::string_dec("1") == "0");
  assert(keta_util::string_inc("0") == "1");
  assert(keta_util::string_dec("100") == "99");
  assert(keta_util::string_inc("99") == "100");
}

int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv) {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << setprecision(20);

  string_util();
  tdpc_e();
  joi2012yo_f();
  abc235_f();
  abc208_e_exp();
  abc208_e_otf();
  abc029_d();
  arc127_a();
  awc0200_m();
  
  cerr << "ok" << endl;
  return 0;
}

