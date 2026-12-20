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

// @@ !! LIM(debug forall flatUmap)

void test1() {
  flat_umap<ll, ll> mp(10);
  assert(mp.size() == 0);
  mp[5] = 10;
  mp[8] = 16;
  assert(mp.size() == 2);
  assert(mp[5] == 10);
  auto it5 = mp.find(5);
  auto it2 = mp.find(2);
  assert(it5->first == 5);
  assert(it5->second == 10);
  assert(it2 == mp.end());
  assert(mp[4] == 0);
  auto it4 = mp.find(4);
  assert(it4->second == 0);
  mp[4] = 8;
  auto it4a = mp.find(4);
  assert(it4a->second == 8);
  mp.try_emplace(4, 20);
  assert(it4a->second == 8);
  mp.try_emplace(6, 12);
  auto it6 = mp.find(6);
  assert(it6->second == 12);

  mp.erase(4);
  mp.erase(it6);

  set<ll> ss;
  for (auto [k, v] : mp) ss.insert(k);
  assert(ss == set<ll>({5, 8}));
  assert(mp.size() == 2);
  assert(ssize(mp) == 2);

  // conformance to the standard
  using I = flat_umap<ll, ll>::fl_iterator;
  static_assert(std::forward_iterator<I>);

};


int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv) {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  cout << setprecision(20);

  test1();

  cerr << "ok" << endl;
  return 0;
}

