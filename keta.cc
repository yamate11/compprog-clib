/*
  keta DP
*/

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN(unordered_map) ---- keta.cc

template <typename S, typename SS, int dimsize, bool otfState, 
          typename trans_tp, typename val_update_tp, typename is_acc_tp>
struct ketaDP {

  struct vals_tp {
    S  num{};
    SS val{};
    vals_tp& operator+=(const vals_tp& o) {
      num += o.num;
      val += o.val;
      return *this;
    }
    vals_tp operator+(const vals_tp& o) const {
      vals_tp ret = *this;
      return ret += o;
    }
  };

  using data_tp = conditional_t<otfState, safe_umap<ll, vals_tp>, vector<vals_tp>>;
  using state_tp = array<ll, dimsize>;

  ll base;
  state_tp dims;    // also used as the bottom state
  ll init_state;
  trans_tp trans;
  val_update_tp val_update;
  is_acc_tp is_acc;
  bool init_state_set = false;

  ketaDP(ll base_, state_tp dims_, state_tp init_state_, trans_tp trans_, val_update_tp val_update_, is_acc_tp is_acc_)
    : base(base_), dims(dims_), init_state(enc(init_state_)),
      trans(trans_), val_update(val_update_), is_acc(is_acc_) {}

  state_tp dec(ll e) const {
    state_tp ret;
    for (ll i = dimsize - 1; i >= 1; i--) {
      ret[i] = e % dims[i];
      e /= dims[i];
    }
    ret[0] = e;
    return ret;
  }

  ll enc(state_tp s) const {
    ll e = s[0];
    for (ll i = 1; i < dimsize; i++) e = e * dims[i] + s[i];
    return e;
  }

  vals_tp run(const string& s) {
    ll eq_state = init_state;
    ll az_state = init_state;

    data_tp data_empty;
    if constexpr (not otfState) {
      ll stsize = 1;
      for (ll i = 0; i < dimsize; i++) stsize *= dims[i];
      data_empty = data_tp(stsize);
    }
    data_tp data = data_empty;

    // We assume that the vals in az_vals are 0 except for count
    vals_tp eq_vals;
    vals_tp az_vals;
    eq_vals.num = az_vals.num = 1;

    auto calc_vals = [&](ll sidx, ll d, const vals_tp& old_vals) -> vals_tp {
      vals_tp ret;
      ret.num = old_vals.num;
      ret.val = val_update(old_vals.val, old_vals.num, d, dec(sidx));
      return ret;
    };
    auto trans_ord_states = [&](ll d_start, ll d_lim, ll sidx, bool az, const vals_tp& old_vals) {
      for (ll d = d_start; d < d_lim; d++) {
        state_tp new_st = trans(d, az, dec(sidx));
        if (new_st != dims) { // check for the bottom state
          ll new_sidx = enc(new_st);
          data[new_sidx] += calc_vals(sidx, d, old_vals);
        }
      }
    };
    auto trans_eq_state = [&](ll d, bool az) -> void {
      ll prev_eq_state = eq_state;
      state_tp new_st = trans(d, az, dec(prev_eq_state));
      if (new_st != dims) { // check for the bottom state
        eq_state = enc(new_st);
        eq_vals = calc_vals(prev_eq_state, d, eq_vals);
      }else {
        eq_vals = vals_tp{};
      }
    };

    // for "[lo, hi] -> [0, hi] - [0, lo - 1]" convention
    if (s == "" or s == "0") { return vals_tp{}; }

    for (ll i = 0; i < ssize(s); i++) {
      ll n0 = s[i] - '0';
      auto prev_data = move(data);
      data = data_empty;

      // Now we update values.
      //   A state consists of (eq, az, p).  eq and az are boolean and p in (dims[0], ..., dims[dimsize-1]).
      //   In data[p], we store the sum of the values for strings in state (false, false, p).
      //   eq_state keeps the unique p s.t. (true, ?, p) has a string.  eq_vals is the value for that state.
      //   az_state keeps the unique p s.t. (?, true, p) has a string.  az_vals is the value for that state.
      //   eq_state and eq_vals can be changed while we process the digits, but az_state and az_vals stay the same.
      //   In particular, az_vals[0] == 1 and az_vals[k] == 0 for k > 0.
      if (i == 0) {
        if (n0 == 0) { throw runtime_error("ketaDP: the first digit should not be zero."); }
        assert(eq_state == az_state);
        trans_ord_states(1, n0, az_state, true, az_vals);
        trans_eq_state(n0, true);
      }else {
        trans_ord_states(1, base, az_state, true, az_vals);    // az -> ordinary
        trans_ord_states(0, n0, eq_state, false, eq_vals);     // eq -> ordinary
        trans_eq_state(n0, false);                            // eq -> eq
        if constexpr (otfState) {
          for (const auto& [sidx, vs] : prev_data) {
            trans_ord_states(0, base, sidx, false, vs);
          }
        }else {
          for (ll sidx = 0; sidx < ssize(prev_data); sidx++) {
            trans_ord_states(0, base, sidx, false, prev_data[sidx]);
          }
        } // ordinary -> ordinary 
      }
    }

    vals_tp ret;
    if constexpr (otfState) {
      for (const auto& [sidx, vs] : data)           if (is_acc(dec(sidx))) {
          ret += vs;
        }
    }else{
      for (ll sidx = 0; sidx < ssize(data); sidx++) if (is_acc(dec(sidx))) {
          ret += data[sidx];
        }
    }
    if (is_acc(dec(eq_state))) {
      ret += eq_vals;
    }
    return ret;
  }

};


namespace keta_util {

  // for "[lo, hi] -> [0, hi] - [0, lo)" convention and alike
  string& string_dec_self(string& s) {
    auto sub = [&]() -> void {
      for (ll i = ssize(s) - 1; i >= 0; i--) {
        if (s[i] != '0') { s[i]--; return; }
        s[i] = '9';
      }
      throw runtime_error("ketaDP.string_dec: unexpected end of loop");
    };
    sub();
    if (s[0] == '0' and ssize(s) >= 2) {
      for (ll i = 0; i < ssize(s) - 1; i++) s[i] = s[i + 1];
      s.pop_back();
    }
    return s;
  }
  string string_dec(const string& s) {
    string ret = s;
    return string_dec_self(ret);
  }

  string& string_inc_self(string& s) {
    for (ll i = ssize(s) - 1; i >= 0; i--) {
      if (s[i] != '9') { s[i]++; return s; }
      s[i] = '0';
    }
    s += '0';
    s[0] = '1';
    return s;
  }
  string string_inc(const string& s) {
    string ret = s;
    return string_inc_self(ret);
  }

}


// @@ !! END ---- keta.cc


