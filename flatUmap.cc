/*
  flat unordered map
  https://yamate11.github.io/blog/posts/2026/12-20-flat-unordered-map-lib/
*/

//////////////////////////////////////////////////////////////////////
// See help of libins command for dependency spec syntax.
// @@ !! BEGIN(unordered_map) ---- flatUmap.cc

template <typename Key, typename T, typename Hash = safe_custom_hash<Key>>
struct flat_umap {

  using value_type = pair<const Key, T>;

  struct fl_iterator {
    using iterator_category = forward_iterator_tag;
    using iterator_concept = forward_iterator_tag;
    using difference_type = ptrdiff_t;
    using value_type = pair<const Key, T>;
    using reference  = value_type&;
    using pointer    = value_type*;

    flat_umap *mp = nullptr;
    size_t i = 0;

    fl_iterator() = default;
    fl_iterator(flat_umap *mp_, size_t i_) : mp(mp_), i(i_) {}

    bool operator ==(const fl_iterator& o) const =default;

    reference operator*()  const { return  *mp->data[i]; }
    pointer   operator->() const { return &*mp->data[i]; }

    fl_iterator& operator++() {
      while (true) {
        i++;
        if ((ll)i == mp->cap or mp->data[i]) break;
      }
      return *this;
    }
    fl_iterator operator++(int) {
      auto old = *this;
      ++*this;
      return old;
    }

  };

  fl_iterator begin() {
    for (ll h = 0; h < cap; h++) if (data[h]) return fl_iterator(this, h);
    return end();
  }
  fl_iterator end()   { return fl_iterator(this, cap); }

  ll cap;
  ll num_unused;
  size_t size_keys = 0;
  vector<optional<value_type>> data;
  vector<bool> deleted;
  [[no_unique_address]] Hash hash_func{};

  flat_umap(ll exp_size, double cap_coeff = 2.0)
    : cap(bit_ceil((size_t)max(2LL, llround((double)exp_size * cap_coeff)))),
      num_unused(cap), data(cap), deleted(cap) {}

  fl_iterator find(const Key& k) {
    ll h = hash_func(k) & (cap - 1);
    while (true) {
      if (not data[h] and not deleted[h]) return end();
      else if (data[h] and data[h]->first == k) return fl_iterator(this, h);
      h = (h + 1) & (cap - 1);
    }
  }

  template <typename... Args>
  pair<fl_iterator, bool> try_emplace(const Key& k, Args&&... args) {
    ll h = hash_func(k) & (cap - 1);
    ll h0 = -1;
    while (true) {
      if (not data[h] and not deleted[h]) {
        if (h0 >= 0) h = h0;
        else {
          if (num_unused == 1) throw runtime_error("flat_umap::try_emplace: no space left.");
          num_unused--;
        }
        data[h].emplace(k, T(forward<Args>(args)...));
        deleted[h] = false;
        size_keys++;
        return {fl_iterator(this, h), true};
      }else if (deleted[h]) {
        if (h0 < 0) h0 = h;
      }else if (data[h]->first == k) {
        return {fl_iterator(this, h), false};
      }
      h = (h + 1) & (cap - 1);
    }
  }

  void erase(fl_iterator it) {
    if (it.mp != this or it.i >= (size_t)cap or not data[it.i]) {
      throw runtime_error("flat_umap::erase: invalid iterator.");
    }
    ll h = it.i;
    data[h].reset();
    deleted[h] = true;
    size_keys--;
  }

  fl_iterator erase_with_return(fl_iterator it) {
    erase(it);
    return ++it;
  }

  size_t erase(const Key& k) {
    auto it = find(k);
    if (it == end()) return 0;
    erase(it);
    return 1;
  }

  T& operator[](const Key& k) {
    auto [it, b] = try_emplace(k);
    return it->second;
  }

  size_t size() const { return size_keys; }
  bool empty() const { return size_keys == 0; }
  bool contains(const Key& k) { return find(k) != end(); }

};


// @@ !! END ---- flatUmap.cc


