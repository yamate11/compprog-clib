/*
  keta DP
*/

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN() ---- keta.cc

template <typename S, bool otfState = false, int dimlen>
struct ketaDP {
  array<ll, N> dims;

  template <typename... T>
  ketaDP(T... args) : dims{args...} {}

  array<ll, N> dec(ll e) const {
    array<ll, N> ret;
    for (int i = dimlen - 1; i >= 1; i--) {
      ret[i] = e % dims[i];
      e /= dims[i];
    }
    ret[0] = e;
    return ret;
  }

  template <typename... T>
  ll enc(T... args) const {
    static_assert(sizeof...(T) == dimlen);
    array<ll, dimlen> v{args...};
    ll e = v[0];
    for (int i = 1; i < dimlen; i++) e = e * dims[i] + v[i];
    return e;
  }


};

template <typename... T>
ketaDP(T...) -> ketaDP<sizeof...(T)>;


// @@ !! END ---- keta.cc

