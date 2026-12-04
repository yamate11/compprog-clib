/*
  keta DP
*/

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN(unordered_map) ---- keta.cc

#if DEBUG
int debugLevel = 1;

template <class... Rest>
void levDbgLog(int lev, Rest&&... rest) { if (debugLevel >= lev) dbgLog(forward<Rest>(rest)...); }

template <class... Rest>
void levDbgLogK(int lev, Rest&&... rest) { if (debugLevel >= lev) dbgLogK(forward<Rest>(rest)...); }

template <class... Rest>
void levDbgLogKL(int lev, Rest&&... rest) { if (debugLevel >= lev) dbgLogKL(forward<Rest>(rest)...); }

#define SET_DEBUG_LEVEL(lev)  debugLevel = (lev)
#define LLOG(lev, ...)        levDbgLog(lev, true, __VA_ARGS__)
#define LLOGNNL(lev, ...)     levDbgLog(lev, false, __VA_ARGS__)
#define LLOGK(lev, ...)       levDbgLogK(lev, #__VA_ARGS__, __VA_ARGS__)
#define LLOGKL(lev, lab, ...) levDbgLogKL(lev, lab, #__VA_ARGS__, __VA_ARGS__)


#else  // DEBUG

#define SET_DEBUG_LEVEL(lev)
#define LLOG(lev, ...)
#define LLOGNNL(lev, ...)
#define LLOGK(lev, ...)
#define LLOGKL(lev, lab, ...)

#endif // DEBUG

template <typename T, size_t dimsize>
array<T, dimsize>& operator+=(array<T, dimsize>& a1, const array<T, dimsize>& a2) {
  for (size_t i = 0; i < dimsize; i++) a1[i] += a2[i];
  return a1;
}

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

#if DEBUG
  void show_states(int lev, const auto& data, const auto& eq_state, const auto& eq_vals) const {
    if (debugLevel < lev) return;

    auto show_one = [&](ll sidx, vals_tp vs) -> int {
      if (vs == vals_tp{}) return 0;
      state_tp st = dec(sidx);
      char acc = is_acc(st) ? 'A' : '.';
      cerr << "  " << acc << " " << g_show(st) << "  " << g_show(vs.num) << " " << g_show(vs.val) << "\n";
      return 1;
    };

    DLOG("** ordinary states  (acc/state/num/vals)");
    ll cnt = 0;
    if constexpr (otfState) { for (const auto& [sidx, vs] : data) cnt += show_one(sidx, vs); }
    else                    { for (ll sidx = 0; sidx < ssize(data); sidx++) cnt += show_one(sidx, data[sidx]); }
    if (cnt == 0) DLOG("  (NONE)");
    DLOG("** eq state");
    if (eq_vals.num == 0) DLOG("  (NONE)");
    else show_one(eq_state, eq_vals);
  }

#define SHOW_TRANS(a,b,c,d,e,f,g,h,i) show_trans(a,b,c,d,e,f,g,h,i)

  void show_trans(bool az, bool eq, ll prev_sidx, vals_tp prev_vals, ll d, bool is_bottom,
                  bool new_eq, ll new_sidx, vals_tp new_vals) const {
    if (debugLevel < 4) return;
    if (prev_vals == vals_tp{}) return;
    string s_prev_ae = string() + (az ? 'Z' : '.') + (eq ? 'E' : '.');
    string s_prev_state = g_show(dec(prev_sidx));
    string s_prev_num = g_show(prev_vals.num);
    string s_prev_val = g_show(prev_vals.val);
    string s_d = to_string(d);
    string s_new;
    if (is_bottom) s_new = "(bottom)";
    else {
      string s_new_ae = string(".") + (new_eq ? 'E' : '.');
      string s_new_state = g_show(dec(new_sidx));
      string s_new_num = g_show(new_vals.num);
      string s_new_val = g_show(new_vals.val);
      s_new = s_new_ae + " " + s_new_state + " " + s_new_val;
    }
    string s = s_prev_ae + " " + s_prev_state + " " + s_prev_val + \
      " ; #(" + s_prev_num + ") ; in(" + s_d + ") ; " + s_new;
    DLOG("  " + s);
  }

#else   // DEBUG
#define SHOW_TRANS(a,b,c,d,e,f,g,h,i)
#endif  // DEBUG

  vals_tp run(const string& s) const {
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

    auto calc_vals = [&](ll sidx, bool az, ll d, const vals_tp& old_vals) -> vals_tp {
      vals_tp ret;
      ret.num = old_vals.num;
      ret.val = val_update(dec(sidx), old_vals.val, old_vals.num, az, d);
      return ret;
    };
    auto trans_ord_states = [&](ll d_start, ll d_lim, ll sidx, bool az, [[maybe_unused]] bool eq,
                                const vals_tp& old_vals) {
      if (old_vals == vals_tp{}) return;
      for (ll d = d_start; d < d_lim; d++) {
        state_tp new_st = trans(dec(sidx), az, d);
        if (new_st != dims) { // check for the bottom state
          ll new_sidx = enc(new_st);
          auto vals = calc_vals(sidx, az, d, old_vals);
          data[new_sidx] += vals;
          SHOW_TRANS(az, eq, sidx, old_vals, d, false, false, new_sidx, vals);
        }else {
          SHOW_TRANS(az, eq, sidx, old_vals, d, true, false, 0, vals_tp{});
        }
      }
    };
    auto trans_eq_state = [&](ll d, bool az) -> void {
      if (eq_vals == vals_tp{}) return;
      ll prev_eq_state = eq_state;
      vals_tp prev_eq_vals = eq_vals;
      state_tp new_st = trans(dec(prev_eq_state), az, d);
      if (new_st != dims) { // check for the bottom state
        eq_state = enc(new_st);
        eq_vals = calc_vals(prev_eq_state, az, d, prev_eq_vals);
        SHOW_TRANS(az, true, prev_eq_state, prev_eq_vals, d, false, true, eq_state, eq_vals);
      }else {
        eq_vals = vals_tp{};
        SHOW_TRANS(az, true, prev_eq_state, prev_eq_vals, d, true, false, 0, vals_tp{});
      }
    };

    // for "[lo, hi] -> [0, hi] - [0, lo - 1]" convention
    if (s == "" or s == "0") { return vals_tp{}; }

    for (ll i = 0; i < ssize(s); i++) {
      ll n0 = s[i] - '0';
      LLOGKL(3, "******** ", i, n0);
      auto prev_data = move(data);
      data = data_empty;

      // Now we update values.
      //   A state consists of (eq, az, p).  eq and az are boolean and p in (dims[0], ..., dims[dimsize-1]).
      //   In data[p], we store the sum of the values for strings in state (false, false, p).
      //   eq_state keeps the unique p s.t. (true, ?, p) has a string.  eq_vals is the value for that state.
      //   az_state keeps the unique p s.t. (?, true, p) has a string.  az_vals is the value for that state.
      //   eq_state and eq_vals can be changed while we process the digits, but az_state and az_vals stay the same.
      //   In particular, az_vals[0] == 1 and az_vals[k] == 0 for k > 0.
      LLOG(4, "** transitions   (<before> az eq state vals ; #(num) ; in(input) ; <after> az eq state vals(contrib))");
      if (i == 0) {
        if (n0 == 0) { throw runtime_error("ketaDP: the first digit should not be zero."); }
        assert(eq_state == az_state);
        trans_ord_states(1, n0, az_state, true, true, az_vals);
        trans_eq_state(n0, true);
      }else {
        trans_ord_states(1, base, az_state, true, false, az_vals);    // az -> ordinary
        trans_ord_states(0, n0, eq_state, false, true, eq_vals);      // eq -> ordinary
        trans_eq_state(n0, false);                                    // eq -> eq
        if constexpr (otfState) {
          for (const auto& [sidx, vs] : prev_data) {
            trans_ord_states(0, base, sidx, false, false, vs);
          }
        }else {
          for (ll sidx = 0; sidx < ssize(prev_data); sidx++) {
            trans_ord_states(0, base, sidx, false, false, prev_data[sidx]);
          }
        } // ordinary -> ordinary 
      }
#if DEBUG
      show_states(3, data, eq_state, eq_vals);
#endif
    }

#if DEBUG
    LLOG(2, "******** final states");
    show_states(2, data, eq_state, eq_vals);
#endif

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

  void cmp_single(ll upto, auto exp) const {
    for (ll n = 1; n <= upto; n++) {
      string sn = to_string(n);

      auto f = [&](bool b) -> pair<state_tp, SS> {
        state_tp st{};
        SS val{};
        for (ll i = 0; i < ssize(sn); i++) {
          state_tp prev_st = st;
          SS prev_val = val;
          st = trans(prev_st, i == 0, sn[i] - '0');
          val = val_update(prev_st, prev_val, 1, i == 0, sn[i] - '0');
          if (b) {
            DLOGK(i, sn[i], st, val);
          }
        }
        return {st, val};
      };
      auto [r_st, r_val] = f(false);
      bool r_acc = is_acc(r_st);
      auto [e_st, e_val, e_acc] = exp(sn);
      if (e_st != r_st or e_val != r_val or e_acc != r_acc) {
        DLOGKL("Inconsistent results for ", n);
        DLOGKL("Expected: ", e_st, e_val, e_acc);
        DLOGKL("Results:  ", r_st, r_val, r_acc);
        DLOG("Transitions: ");
        f(true);
        return;
      }
    }
    cerr << "The results are identical." << endl;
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


