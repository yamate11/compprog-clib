#include <bits/stdc++.h>
#include <cassert>
using ll = long long;
using u64 = unsigned long long;
using namespace std;

/*
  Wavelet Matrix
  https://yamate11.github.io/blog/posts/2025/05-17-wavelet-matrix-lib/
 */

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN() ---- wavelet.cc

struct BitVector {
  ll N;
  ll vsize;
  vector<int> vs;
  vector<u64> vb;
  bool built;
  BitVector() = default;
  BitVector(ll N_) : N(N_), vsize((N + 63) / 64), vs(vsize + 1), vb(vsize), built(false) {}
  void set(bool val, int k) {
    if (built) throw runtime_error("already built.");
    if (val) vb[k >> 6] |=   1ULL << (k & 63);
    else     vb[k >> 6] &= ~(1ULL << (k & 63));
  }
  bool at(ll k) { return static_cast<bool>(vb[k >> 6] >> (k & 63) & 1); }
  void build() {
    if (not built) {
      for (ll i = 0; i < vsize; i++) vs[i + 1] = vs[i] + popcount(vb[i]);
      built = true;
    }
  }
  ll rank(bool val, ll k) {
    if (not built) build();
    ll cnt1 = (k >= N) ? vs.back() : vs[k >> 6] + popcount(vb[k >> 6] & ((1ULL << (k & 63)) - 1));
    if (val) return cnt1;
    else     return k - cnt1;
  }

  // for debugging
  vector<bool> vec_view() {
    vector<bool> vec(N);
    for (ll i = 0; i < N; i++) vec[i] = at(i);
    return vec;
  }

};

struct WaveletMatrix {
  ll N;
  ll ht;
  vector<BitVector> vbv;
  vector<int> mid;

  pair<bool, ll> _h_rest(ll h, ll t) { return {t >> h & 1, t & ((1LL << h) - 1)}; }

  WaveletMatrix() = default;
  WaveletMatrix(const auto& vec, ll amax = -1) { _init(vec, amax); }
  void _init(const auto& vec, ll amax) {
    if (amax < 0) {
      amax = vec.empty() ? 1 : *max_element(vec.begin(), vec.end());
      if (not vec.empty() and (ll)*min_element(vec.begin(), vec.end()) < 0) {
        throw runtime_error("WaveletMatrix:negative element in vector");
      }
    }
    N = ssize(vec);
    ht = bit_width((u64)amax);
    vbv = vector(ht, BitVector(N));
    mid = vector<int>(ht);
    vector tmpA{vec, vector<ll>(N)};
    vector tmpB(2, vector<ll>(N));
    vector<ll> a{N, 0};
    vector<ll> b{0, 0};
    for (ll h = ht - 1; h >= 0; h--) {
      for (int e = 0; e < 2; e++) {
        for (ll i = 0; i < a[e]; i++) {
          auto [x, y] = _h_rest(h, tmpA[e][i]);
          vbv[h].set(x, (int)(e == 0 ? i : a[0] + i));
          tmpB[x][b[x]++] = y;
        }
      }
      mid[h] = (int)b[0];
      swap(tmpA, tmpB);
      a = b;
      b[0] = b[1] = 0;
    }
  }
  
  pair<ll, ll> _next_range(bool x, ll l, ll r, ll h) {
    return {x * mid[h] + vbv[h].rank(x, l), x * mid[h] + vbv[h].rank(x, r)};
  }

  // vec[p]
  ll access(ll p) {
    ll ret = 0;
    for (ll h = ht - 1; h >= 0; h--) {
      bool x = vbv[h].at(p);
      if (x == 1) ret |= 1LL << h;
      if (x == 0) p =          vbv[h].rank(0, p);
      else        p = mid[h] + vbv[h].rank(1, p);
    }
    return ret;
  }

  // #{ i < r : vec[i] == t }
  ll rank(ll t, ll r) {
    r = min(r, N);
    if (r <= 0) return 0;
    if (t < 0) return 0;
    if (bit_width((u64)t) > ht) return 0;
    ll l = 0;
    for (ll h = ht - 1; h >= 0; h--) {
      ll x = t >> h & 1;
      tie (l, r) = _next_range(x, l, r, h);
    }
    return r - l;
  }

  // #{ i \in [l, r) : vec[i] == t }
  ll rank(ll t, ll l, ll r) {
    if (r <= l) return 0;
    return rank(t, r) - rank(t, l);
  }

  // k-th smallest value in vec[l, r)   (k is 0-based)
  ll kth_smallest(ll k, ll l, ll r) {
    r = min(r, N);
    l = max(l, 0LL);
    if (k < 0 or k >= r - l) throw runtime_error("k out of range");
    ll ret = 0;
    for (ll h = ht - 1; h >= 0; h--) {
      ll num0 = vbv[h].rank(0, r) - vbv[h].rank(0, l);
      bool x = k >= num0;
      if (x) {
        k -= num0;
        ret |= 1LL << h;
      }
      tie(l, r) = _next_range(x, l, r, h);
    }
    return ret;
  }

  // k-th largest value in vec[l, r)   (k is 0-based)
  ll kth_largest(ll k, ll l, ll r) {
    r = min(r, N);
    l = max(l, 0LL);
    if (k < 0 or k >= r - l) throw runtime_error("k out of range");
    return kth_smallest(r - l - 1 - k, l, r);
  }

  // #{ i \in [l, r) : vec[i] < hi }
  ll range_freq(ll hi, ll l, ll r) {
    r = min(r, N);
    l = max(l, 0LL);
    if (r <= l) return 0;
    if (hi <= 0) return 0;
    if (bit_width((u64)hi) > ht) return r - l;
    ll ret = 0;
    for (ll h = ht - 1; h >= 0; h--) {
      ll x = hi >> h & 1;
      if (x == 1) ret += vbv[h].rank(0, r) - vbv[h].rank(0, l);
      tie(l, r) = _next_range(x, l, r, h);
    }
    return ret;
  }

  // #{i \in [l, r) : lo <= vec[i] < hi }
  ll range_freq(ll lo, ll hi, ll l, ll r) {
    if (r <= l) return 0;
    if (hi <= lo) return 0;
    return range_freq(hi, l, r) - range_freq(lo, l, r);
  }


};



// @@ !! END ---- wavelet.cc
