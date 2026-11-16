#include <bits/stdc++.h>
#include <cassert>
typedef long long int ll;
using namespace std;
#define REP2(i, a, b) for (ll i = (a); i < (b); i++)
#define REP2R(i, a, b) for (ll i = (a); i >= (b); i--)
#define REP(i, b) REP2(i, 0, b)
#define ALL(coll) (coll).begin(), (coll).end()
#define SIZE(v) ((ll)((v).size()))

// @@ !! LIM(keta mod digit)

void joi2012yo_f() {
  using Fp = FpB;

  string A; cin >> A;
  string B; cin >> B;
  ll M; cin >> M;

  const ll FIRST = 0;
  const ll UP = 1;
  const ll DOWN = 2;

  auto f = [&](const string& P) -> Fp {
    ketaDP<Fp, false> keta(array{10, 3});
    auto tr = [&](ll sidx, ll d, bool eq, bool az, bool i) -> ll {
      auto [x, tp] = keta.dec(sidx);
      if (az) {
        return keta.enc(0, FIRST); 
      }else if (tp == FIRST) {
        if (d > x) return keta.enc(d, UP); 
        else if (d < x) return keta.enc(d, DOWN);
        else return keta.enc(-1, -1);
      }else if (tp == UP) {
        if (d < x) return keta.enc(d, DOWN);
        else return keta.bottom;
      }else if (tp == DOWN) {
        if (d > x) return keta.enc(d, UP);
        else return keta.bottom;
      }
    };
    auto acc = [&](ll sidx) -> bool { return true; };
    keta.set(keta.enc(0, FIRST), 0, 1);
    keta.run(tr, P);
    return keta.sumacc(acc)[0];
  };

  // yet to be written for the answer
}

#if 0
void abc235_f() {
  string N; cin >> N;
  ll M; cin >> M;
  vector<ll> C(M);
  vector<ll> pos(10, -1LL);
  REP(i, 0, M) {
    ll c; cin >> c;
    C[i] = c;
    pos[c] = i;
  }

  ketaDP<Fp> keta({1LL << M});
  auto tr = [&](ll i, bool eq, bool az, ll sidx, ll d) -> ll {
    if (pos[d] >= 0) return sidx | (1LL << pos[d]);
    else return sidx;
  };
  auto fcoef = [&](ll i, bool eq, bool az, ll sidx, ll d, ll vidx) -> vector<ll> {
    return {d, 10};
  };
  auto acc = [&](ll sidx) -> bool { return sidx == (1LL << M) - 1; };
  keta.set(0, 1);
  keta.run(tr, acc, N);
  return keta.allac()[1];
}

void abc208_e() {
  digit_util du(10);
  ll N; cin >> N;
  ll K; cin >> K;
  
  ketaDP<ll> keta(implicit);
  auto tr = [&](ll i, bool eq, bool az, ll sidx, ll d) -> ll {
    if (az) return d;
    return min(sidx * d, K + 1);
  };
  auto acc = [&](ll sidx) -> bool { return sidx <= K; };
  keta.set(0, 1);
  keta.run(tr, acc, du.to_string(N));
  return keta.allac()[0];
}
#endif

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << setprecision(20);



  cerr << "ok" << endl;
  return 0;
}

