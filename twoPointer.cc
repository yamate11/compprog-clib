/*
  two-pointers (shakutori)
  https://yamate11.github.io/blog/posts/2026/06-30-two-pointer/
 */

//////////////////////////////////////////////////////////////////////
// @@ !! BEGIN() ---- twoPointers.cc

template <bool while_flag, typename prev_val_tp, bool itvl = false, bool itvl_ne = false>
void tp_run(ll l_max, ll r_max, ll& l, ll& r, auto cond, auto func, auto inc_l, auto inc_r,
            prev_val_tp& prev_val, auto comp_val) {
  auto b_inc_l = [&l, &inc_l] { inc_l(); l++; };
  auto b_inc_r = [&r, &inc_r] { inc_r(); r++; };

  bool r_exceeded = false;
  if (l > l_max or r > r_max) return;  // just for safety
  if constexpr (itvl) {
    if (l_max != r_max) throw runtime_error("tp_run: itvl == true and l_max != r_max");
    while (l > r) b_inc_r();
    if constexpr (itvl_ne) {
      if (l == r) {
        if (r == r_max) return;
        b_inc_r();
      }
    }
  }
  while (true) {
    while (not r_exceeded) {
      if (cond() != while_flag) break;
      prev_val = comp_val();
      if (r == r_max) {
        r_exceeded = true;
        r = r_max + 1;      // to make r - 1 == "previous r value"
        break;
      }
      b_inc_r();
    }
    if (not while_flag and r_exceeded) break;
    func();
    if (l == l_max) break;  // inc_l() should not be called when l == lmax
    if constexpr (itvl) {
      if (l == r) b_inc_r();
      if constexpr (itvl_ne) {
        if (l + 1 == r) {
          if (r == r_max) break;
          b_inc_r();
        }
      }
    }
    b_inc_l();
  }
}

void tp_dummyf_void() {}
ll tp_dummyf_ll() { return 0LL; }
ll tp_dummydata;

template <bool itvl = false, bool itvl_ne = false>
void tp_run_until(ll l_max, ll r_max, ll& l, ll& r, auto cond, auto func, auto inc_l, auto inc_r) {
  tp_run<false, ll, itvl, itvl_ne>(l_max, r_max, l, r, cond, func, inc_l, inc_r, tp_dummydata, tp_dummyf_ll);
}

template <bool itvl = false, bool itvl_ne = false, typename prev_val_tp = ll, typename comp_val_tp = ll (*)()>
void tp_run_while(ll l_max, ll r_max, ll& l, ll& r, auto cond, auto func, auto inc_l, auto inc_r,
                  prev_val_tp& prev_val = tp_dummydata, comp_val_tp comp_val = tp_dummyf_ll) {
  tp_run<true, prev_val_tp, itvl, itvl_ne>(l_max, r_max, l, r, cond, func, inc_l, inc_r, prev_val, comp_val);
}

template <typename inc_l_tp = void (*)(), typename inc_r_tp = void (*)()>
void tp_run_until_itvl(ll lr_max, ll& l, ll& r, auto cond, auto func,
                       inc_l_tp inc_l = tp_dummyf_void, inc_r_tp inc_r = tp_dummyf_void) {
  tp_run_until<true, false>(lr_max, lr_max, l, r, cond, func, inc_l, inc_r);
}
template <typename inc_l_tp = void (*)(), typename inc_r_tp = void (*)()>
void tp_run_until_itvl_ne(ll lr_max, ll& l, ll& r, auto cond, auto func,
                          inc_l_tp inc_l = tp_dummyf_void, inc_r_tp inc_r = tp_dummyf_void) {
  tp_run_until<true, true>(lr_max, lr_max, l, r, cond, func, inc_l, inc_r);
}
template <typename inc_l_tp = void (*)(), typename inc_r_tp = void (*)(),
          typename prev_val_tp = ll, typename comp_val_tp = ll (*)()>
void tp_run_while_itvl(ll lr_max, ll& l, ll& r, auto cond, auto func,
                       inc_l_tp inc_l = tp_dummyf_void, inc_r_tp inc_r = tp_dummyf_void,
                       prev_val_tp& prev_val = tp_dummydata, comp_val_tp comp_val = tp_dummyf_ll) {
  tp_run_while<true, false>(lr_max, lr_max, l, r, cond, func, inc_l, inc_r, prev_val, comp_val);
}
template <typename inc_l_tp = void (*)(), typename inc_r_tp = void (*)(),
          typename prev_val_tp = ll, typename comp_val_tp = ll (*)()>
void tp_run_while_itvl_ne(ll lr_max, ll& l, ll& r, auto cond, auto func,
                          inc_l_tp inc_l = tp_dummyf_void, inc_r_tp inc_r = tp_dummyf_void,
                          prev_val_tp& prev_val = tp_dummydata, comp_val_tp comp_val = tp_dummyf_ll) {
  tp_run_while<true, true>(lr_max, lr_max, l, r, cond, func, inc_l, inc_r, prev_val, comp_val);
}

#if 0
void tp_run_until_simple(ll lr_max, ll& l, ll& r, auto cond, auto func) {
  tp_run_until_itvl(lr_max, l, r, cond, func, tp_dummyf_void, tp_dummyf_void);
}
void tp_run_until_simple_ne(ll lr_max, ll& l, ll& r, auto cond, auto func) {
  tp_run_until_itvl_ne(lr_max, l, r, cond, func, tp_dummyf_void, tp_dummyf_void);
}
void tp_run_while_simple(ll lr_max, ll& l, ll& r, auto cond, auto func) {
  tp_run_while_itvl<ll>(lr_max, l, r, cond, func, tp_dummyf_void, tp_dummyf_void);
}
void tp_run_while_simple_ne(ll lr_max, ll& l, ll& r, auto cond, auto func) {
  tp_run_while_itvl_ne<ll>(lr_max, l, r, cond, func, tp_dummyf_void, tp_dummyf_void);
}
#endif

// @@ !! END ---- twoPointers.cc

