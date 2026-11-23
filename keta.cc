/*
  keta DP
*/

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN() ---- keta.cc

template <typename S, int valtypes, int dimsize, bool otfState>
struct ketaDP {
  ll base = 10;  // for the moment
  array<ll, dimsize> dims;
  using st_val_tp = arrays<S, valtypes>;
  using vals_tp = conditional_t<otfState, unordered_map<ll, st_val_tp>, vector<st_val_tp>>;
  vals_tp vals;
  ll eq_state;
  st_val_tp eq_val;
  ll az_state;
  st_val_tp az_val;

  template <typename... T>
  ketaDP(T... args) : dims{args...}, eq_state(0), az_state(0) {}

  array<ll, dimsize> dec(ll e) const {
    array<ll, dimsize> ret;
    for (ll i = dimsize - 1; i >= 1; i--) {
      ret[i] = e % dims[i];
      e /= dims[i];
    }
    ret[0] = e;
    return ret;
  }

  template <typename... T>
  ll enc(T... args) const {
    static_assert(sizeof...(T) == dimsize);
    array<ll, dimsize> v{args...};
    ll e = v[0];
    for (ll i = 1; i < dimsize; i++) e = e * dims[i] + v[i];
    return e;
  }

  void set_eq_state(ll s) { eq_state = s; }
  void set_az_state(ll s) { az_state = s; }

  void run(auto tr, const string& s, auto fcoef = null_fcoef) {
    vals_tp vals_empty;
    if constexpr (not oftState) {
      ll stsize = 1;
      for (ll i = 0; i < dimsize; i++) stsize *= dims[i];
      vals_empty = vals_tp(stsize);
    }

    vals = vals_empty;
    // We assume that the vals in az_val are 0 except for count
    eq_val = az_val = st_val_tp();
    eq_val[0] = az_val[0] = 1;

    for (ll i = 0; i < ssize(s); i++) {
      ll n0 = s[i] - '0';
      auto prev_vals = move(vals);
      vals = vals_empty;

      auto calc_val_from_coef = [&](ll sidx, ll d, bool eq, bool az, const auto& old_val) -> st_val_tp {
        st_val_tp ret;
        ret[0] = old_val[0];
        for (ll vidx = 1; vidx < valtype; vidx++) {
          st_val_tp coef = fcoef(sidx, d, eq, az, i);
          for (ll k = 0; k < valtype; k++) { ret[vidx] = old_val[k] * coef[k]; }
        }
        return ret;
      };
      auto trans_ord_states = [&](ll d_start, ll d_lim, ll sidx, bool eq, bool az, const auto& old_val) {
        for (ll d = d_start; d < d_lim; d++) {
          ll new_sidx = tr(sidx, d, eq, az, i);
          add_elems(vals[new_sidx], calc_val_from_coef(sidx, d, eq, az, old_val));
        }
      };
      auto trans_eq_state(bool az) {
        ll new_eq_state = tr(eq_state, d, true, az, i);
        eq_val = calc_val_from_coef(eq_state, n0, true, az, eq_val);
        eq_state = new_eq_state;
      };

      // Now we update values.
      //   A state consists of (eq, az, p).  eq and az are boolean and p in (dims[0], ..., dims[dimsize-1]).
      //   In vals[p], we store the sum of the values for strings in state (false, false, p).
      //   eq_state keeps the unique p s.t. (true, ?, p) has a string.  eq_val is the value for that state.
      //   az_state keeps the unique p s.t. (?, true, p) has a string.  az_val is the value for that state.
      //   eq_state and eq_val can be changed while we process the digits, but az_state and az_val stay the same.
      //   In particular, az_val[0] == 1 and az_val[k] == 0 for k > 0.
      if (i == 0) {
        if (n0 == 0) { throw runtime_error("ketaDP: the first digit should not be zero."); }
        assert(eq_state == az_state);
        trans_ord_states(1, n0, az_state, true, true, az_val);
        trans_eq_state(true);
      }else {
        trans_ord_states(1, base, az_state, false, true, az_val);
        trans_ord_states(0, n0, eq_state, true, false, eq_val);
        trans_eq_state(false);
        if constexpr (otfState) {
          for (const auto& [sidx, vs] : prev_vals) { trans_ord_states(0, base, sidx, false, false, vs); }
        }else {
          for (ll sidx = 0; sidx < stsize; sidx++) { trans_ord_states(0, base, sidx, false, false, prev_vals[sidx]); }
        }
      }
    }
  }

  st_val_tp sumacc(auto is_acc) {
    st_val_tp ret;
    auto sub = [&](ll i, const auto& vs) {
      for (ll j = 0; j < valtypes; j++) ret[i][j] += vs[j];
    };
    if constexpr (otfState) {
      for (const auto& [i, vs] : vals) sub(i, vs);
    }else {
      for (ll i = 0; i < stsize; i++) sub(i, vals[i]);
    }
    return ret;
  }

};



// @@ !! END ---- keta.cc


