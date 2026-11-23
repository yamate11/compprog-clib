#include <bits/stdc++.h>
#include <cassert>
typedef long long int ll;
using namespace std;

/*
  sortedIndex

  * sortedIndex2(vec, comp) returns a pair (ord2idx, idx2ord) of vector<INT>:
    - vec[ord2idx[0]], vec[ord2idx[1]], ..., vec[ord2idx[N-1]] is sorted.
    - idx2ord is the reverse of ord2idx
      Thus, vec[i] is the idx2ord[i]-th least element (zero-indexed).
    - comp can be omitted.  The default is less<T>(), where T is the value type of vec.
    - The default of INT is "long long".

  * sortedIndex(vec, comp) returns ord2idx: it is equivallent to sortedIndex2(vec, comp).first.

  * To specify comp with arguments indices rather than values, 
    use sortedIndex2CFAI(n, comp) and sortedIndexCFAI(n, comp), 
    where n is the size of indices and comp is the comparison function.
    See below for an example.

  * std::stable_sort is used by default.  To call std::sort instead, set template parameter STABLE false.

  Typical Usage:

    vector<string> vec = {"bbb", "ccc", "aaa"};

    auto [ord2idx, idx2ord] = sortedIndex2(vec);
      // ord2idx == vector<INT>{2, 0, 1},   idx2ord == vector<INT>{1, 2, 0}
    REP(ii, 0, N) {
      ll i = ord2idx[ii];
      // Now, vec[i] is the ii-th least element of vec.
    }

    auto ord2idx = sortedIndex(vec);   // Same as above if you do not need idx2ord.
    auto ord2idx = sortedIndex(vec, greater<string>());   // reverse order

    vector<ll> vec2{2, 5, 5, 5, 2, 1};
    auto ord2idx = sortedIndexCFAI(ssize(vec2), 
                                   [&](ll i, ll j) { return vec2[i] != vec2[j] ? vec2[i] > vec2[j] : i < j; });
*/

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN() ---- sortedIndex.cc

template<typename INT = long long int, bool STABLE = true>
vector<INT> sortedIndexCFAI(long long int n, auto idx_comp) { // Comparison Function Arguments are Indices
  vector<INT> ret(n);
  iota(ret.begin(), ret.end(), (INT)0);
  if constexpr (STABLE) {
    stable_sort(ret.begin(), ret.end(), idx_comp);
  }else {
    sort(ret.begin(), ret.end(), idx_comp);
  }
  return ret;
}

template<typename INT = long long int, bool STABLE = true,
         typename Collection, typename Comp = less<typename Collection::value_type>>
vector<INT> sortedIndex(const Collection& vec, Comp comp = Comp()) {
  return sortedIndexCFAI<INT, STABLE>(ssize(vec), [&vec, &comp](INT i, INT j) { return comp(vec[i], vec[j]); });
}

template<typename INT = long long int, bool STABLE = true>
pair<vector<INT>, vector<INT>> sortedIndex2CFAI(long long int n, auto idx_comp) {
  auto ord2idx = sortedIndexCFAI<INT, STABLE>(n, idx_comp);
  vector<INT> idx2ord(n);
  for (int i = 0; i < n; i++) idx2ord[ord2idx[i]] = (INT)i;
  return {move(ord2idx), move(idx2ord)};
}

template<typename INT = long long int, bool STABLE = true>
pair<vector<INT>, vector<INT>> sortedIndex2(const auto& vec, auto comp) {
  return sortedIndex2CFAI<INT, STABLE>(ssize(vec), [&vec, &comp](INT i, INT j) { return comp(vec[i], vec[j]); });
}

template<typename INT = long long int, bool STABLE = true, typename Collection>
pair<vector<INT>, vector<INT>> sortedIndex2(const Collection& vec) {
  return sortedIndex2<INT, STABLE>(vec, less<typename Collection::value_type>());
}

// @@ !! END ---- sortedIndex.cc
