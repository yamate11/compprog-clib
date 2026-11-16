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
  using vals_tp = conditional_t<otfState, vector<st_val_tp>, unordered_map<ll, st_val_tp>>;
  vals_tp vals;
  bool use_eq = true;  // for the moment
  ll eq_state;
  st_val_tp eq_val;
  bool use_az = true;  // for the moment
  ll az_state;
  st_val_tp az_val;

  template <typename... T>
  ketaDP(T... args) : dims{args...} {
    if constexpr (not otfState) {
      ll stsize = 1;
      for (ll i = 0; i < dimsize; i++) stsize *= dims[i];
      vals = vals_tp(stsize);
    }
  }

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

  void init_val(ll sidx, const st_val_tp& s) {
    // use_eq?  use_az?
    eq_val = az_val = s;
  }
  
  void run(auto tr, const string& s, auto fcoef = null_fcoef) {
    auto vals_empty = vals;
    for (ll i = 0; i < ssize(s); i++) {
      auto prev_vals = move(vals);
      vals = vals_empty;

      auto sub = [&](ll d_start, ll d_lim, ll sidx, bool eq, bool az, const auto& old_val) {
        for (ll d = d_start; d < d_lim; d++) {
          ll new_sidx = tr(sidx, d, eq, az, i);
          vals[new_sidx][0] += old_val[0];
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(sidx, d, eq, az, i);
            for (ll k = 0; k < valtype; k++) { vals[new_sidx][vidx] += old_val[k] * coef[k]; }
          }
        }
      };
      auto invoke = [&](ll d_start, ll d_lim, bool eq, bool az) {
        if constexpr (otfState) {
          for (const auto& [sidx, vs] : prev_vals) { sub(d_start, d_lim, sidx, eq, az, vs); }
        }else {
          for (ll sidx = 0; sidx < stsize; sidx++) { sub(d_start, d_lim, sidx, eq, az, prev_vals[sidx]); }
        }
      };

      invoke(0, base, false, false);
      ll n0 = s[i] - '0';
      if (i == 0) {
        // use_eq? use_az?
        if (n0 == 0) throw runtime_error("keta: invalid initial character");

        assert(eq_state == az_state);
        for (ll d = 1; d < n0; d++) {
          ll new_sidx = tr(eq_state, d, true, true, i);
          vals[new_sidx][0] += 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(eq_state, d, true, true, i);
            for (ll k = 0; k < valtype; k++) { vals[new_sidx][vidx] += eq_val[k] * coef[k]; }
          }
        }
        {
          ll new_eq_state = tr(eq_state, n0, true, true, i);
          st_val_tp new_eq_val;
          new_eq_val[0] = 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(eq_state, n0, true, true, i);
            for (ll k = 0; k < valtype; k++) { new_eq_val[vidx] += eq_val[k] * coef[k]; }
          }
          eq_state = new_eq_state;
          eq_val = move(new_eq_val);
        }
        {
          ll new_az_state = tr(az_state, 0, true, true, i);
          st_val_tp new_az_val;
          new_az_val[0] = 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(az_state, 0, true, true, i);
            for (ll k = 0; k < valtype; k++) { new_az_val[vidx] += az_val[k] * coef[k]; }
          }
          az_state = new_az_state;
          az_val = move(new_az_val);
        }

      }else {
        for (ll d = 0; d < n0; d++) {
          ll new_sidx = tr(eq_state, d, true, false, i);
          vals[new_sidx][0] += 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(eq_state, d, true, false, i);
            for (ll k = 0; k < valtype; k++) { vals[new_sidx][vidx] += eq_val[k] * coef[k]; }
          }
        }
        {
          ll new_eq_state = tr(eq_state, n0, true, false, i);
          st_val_tp new_eq_val;
          new_eq_val[0] = 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(eq_state, n0, true, false, i);
            for (ll k = 0; k < valtype; k++) { new_eq_val[vidx] += eq_val[k] * coef[k]; }
          }
          eq_state = new_eq_state;
          eq_val = move(new_eq_val);
        }
        for (ll d = 1; d < base; d++) {
          ll new_sidx = tr(az_state, d, false, true, i);
          vals[new_sidx][0] += 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(az_state, d, false, true, i);
            for (ll k = 0; k < valtype; k++) { vals[new_sidx][vidx] += az_val[k] * coef[k]; }
          }
        }
        {
          ll new_az_state = tr(az_state, 0, false, true, i);
          st_val_tp new_az_val;
          new_az_val[0] = 1;
          for (ll vidx = 1; vidx < valtype; vidx++) {
            st_val_tp coef = fcoef(az_state, 0, false, true, i);
            for (ll k = 0; k < valtype; k++) { new_az_val[vidx] += az_val[k] * coef[k]; }
          }
          az_state = new_az_state;
          az_val = move(new_az_val);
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


