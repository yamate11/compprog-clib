#include <bits/stdc++.h>
#include <cassert>
typedef long long int ll;
using namespace std;

/* 
   With iskel environment, you can build a debuggable version by:
       $ DEBUG=1 make
 */

/*
  DLOG() prints obj with operator<< to stderr

    string s1("hello");
    DSTR(s1, "beautiful", 15, 'X');

    pair<int, string> p1({3, "foo"});
    vector<int> v1({10, 5, 2});
    priority_queue<int, vector<int>, decltype(comp)> pq(comp);
    DSTR(p1, v1, pq);

  DCALL(f, a, b, c) is just translated to f(a, b, c)
 */

//-----------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN(streamOut)
// https://github.com/yamate11/compprog-clib/blob/master/debug.cc

template<class T>
void dbgPrintOne(const T& x) {
  if constexpr (HasGShow<T>) {
    cerr << g_show(x);
  } else {
    cerr << x;
  }
}

inline void dbgLog(bool with_nl) {
  if (with_nl) cerr << endl;
}

template <class Head, class... Tail>
void dbgLog(bool with_nl, Head&& head, Tail&&... tail) {
  dbgPrintOne(head);
  if constexpr (sizeof...(tail) > 0) {
    cerr << " ";
    dbgLog(with_nl, forward<Tail>(tail)...);
  } else {
    if (with_nl) cerr << endl;
  }
}

string dbgTrim(string s) {
  int l = 0, r = (int)s.size();
  while (l < r && isspace((unsigned char)s[l])) l++;
  while (l < r && isspace((unsigned char)s[r - 1])) r--;
  return s.substr(l, r - l);
}

vector<string> dbgSplitNames(const string& s) {
  vector<string> res;
  string cur;
  int depth = 0;

  for (char c : s) {
    if (c == '(' || c == '[' || c == '{') depth++;
    if (c == ')' || c == ']' || c == '}') depth--;

    if (c == ',' && depth == 0) {
      res.push_back(dbgTrim(cur));
      cur.clear();
    } else {
      cur += c;
    }
  }

  res.push_back(dbgTrim(cur));
  return res;
}

template<class T>
void dbgLogKOne(const string& name, T&& value) {
  cerr << name << "=";
  dbgPrintOne(forward<T>(value));
}

template<class... Args>
void dbgLogK(const char* names_c, Args&&... args) {
  vector<string> names = dbgSplitNames(names_c);

  int idx = 0;
  auto print_one = [&](auto&& x) {
    if (idx > 0) cerr << " ";
    if (idx < (int)names.size()) {
      dbgLogKOne(names[idx], forward<decltype(x)>(x));
    } else {
      cerr << "?= ";
      dbgPrintOne(forward<decltype(x)>(x));
    }
    idx++;
  };

  (print_one(forward<Args>(args)), ...);
  cerr << endl;
}

template<class Label, class... Args>
void dbgLogKL(Label&& label, const char* names_c, Args&&... args) {
  dbgPrintOne(forward<Label>(label));
  if constexpr (sizeof...(Args) > 0) cerr << " ";

  vector<string> names = dbgSplitNames(names_c);

  int idx = 0;
  auto print_one = [&](auto&& x) {
    if (idx > 0) cerr << " ";
    if (idx < (int)names.size()) {
      dbgLogKOne(names[idx], forward<decltype(x)>(x));
    } else {
      cerr << "?=";
      dbgPrintOne(forward<decltype(x)>(x));
    }
    idx++;
  };

  (print_one(forward<Args>(args)), ...);
  cerr << endl;
}

int debugLevel = 1;

template <class... Rest>
void levDbgLog(int lev, Rest&&... rest) { if (debugLevel >= lev) dbgLog(forward<Rest>(rest)...); }

template <class... Rest>
void levDbgLogK(int lev, Rest&&... rest) { if (debugLevel >= lev) dbgLogK(forward<Rest>(rest)...); }

template <class... Rest>
void levDbgLogKL(int lev, Rest&&... rest) { if (debugLevel >= lev) dbgLogKL(forward<Rest>(rest)...); }



#if DEBUG

  #define DLOG(...)        dbgLog(true, __VA_ARGS__)
  #define DLOGNNL(...)     dbgLog(false, __VA_ARGS__)
  #define DCALL(func, ...) func(__VA_ARGS__)
  #define DLOGK(...)       dbgLogK(#__VA_ARGS__, __VA_ARGS__)
  #define DLOGKL(lab, ...) dbgLogKL(lab, #__VA_ARGS__, __VA_ARGS__)

  #define SET_DEBUG_LEVEL(lev)  debugLevel = (lev)
  #define LLOG(lev, ...)        levDbgLog(lev, true, __VA_ARGS__)
  #define LLOGNNL(lev, ...)     levDbgLog(lev, false, __VA_ARGS__)
  #define LLOGK(lev, ...)       levDbgLogK(lev, #__VA_ARGS__, __VA_ARGS__)
  #define LLOGKL(lev, lab, ...) levDbgLogKL(lev, lab, #__VA_ARGS__, __VA_ARGS__)

#else

  #define DLOG(...)
  #define DLOGNNL(...)
  #define DCALL(func, ...)
  #define DLOGK(...)
  #define DLOGKL(lab, ...)

  #define SET_DEBUG_LEVEL(lev)
  #define LLOG(lev, ...)
  #define LLOGNNL(lev, ...)
  #define LLOGK(lev, ...)
  #define LLOGKL(lev, lab, ...)

#endif

#if DEBUG_LIB
  #define DLOG_LIB   DLOG
  #define DLOGK_LIB  DLOGK
  #define DLOGKL_LIB DLOGKL
#endif

// @@ !! END ----------------------------------------
