#pragma GCC target("popcnt")

#define ll long long
#define bitcnt(a) (__builtin_popcountll(a))
#define bithigh(a) (63-__builtin_clzll(a))
#define lg bithigh
#define ull unsigned ll
template <int N>
struct BitSet{

    static const int K = 64, L = (N+K-1) / K;
    ull a[L]{};

    array<int, 2> _index(int i) const { return {i/K, i%K}; }

    BitSet<N>(ull v = 0){
        a[0] = v;
    }

    BitSet<N>(const string &s){
        for (int p = 0; p < min(N, (int)s.size()); p++){
            if (s[p] == '1'){
                auto [i, j] = _index(p);
                a[i] |= (1ULL<<j);
            }
        }
    }

    template <int M>
    BitSet<N>(const BitSet<M>& x){
        memcpy(a, x.a, min(N, M)*sizeof(ull));
    }

    void Set(int p, bool v = 1){
        auto [i, j] = _index(p);
        if (v) a[i] |= (1ULL<<j);
        else a[i] &= ~(1ULL<<j);
    }

    void Reset(int p){
        auto [i, j] = _index(p);
        a[i] ^= (a[i]&(1ULL<<j));
    }

    void Flip(int p){
        auto [i, j] = _index(p);
        a[i] ^= (1ULL<<j);
    }

    bool Test(int p) const {
        auto [i, j] = _index(p);
        return (a[i]>>j)&1;
    }

    template <int M>
    BitSet<max(N, M)> operator&(const BitSet<M>& x) const {
        if (N < M) return x & *this;
        BitSet<N> bs(x);
        for (int i = 0; i < L; i++) bs.a[i] &= a[i];
        return bs;
    }

    template <int M>
    BitSet<max(N, M)> operator|(const BitSet<M>& x) const {
        if (N < M) return x | *this;
        BitSet<N> bs(x);
        for (int i = 0; i < L; i++) bs.a[i] |= a[i];
        return bs;
    }

    template <int M>
    BitSet<max(N, M)> operator^(const BitSet<M>& x) const {
        if (N < M) return x ^ *this;
        BitSet<N> bs(x);
        for (int i = 0; i < L; i++) bs.a[i] ^= a[i];
        return bs;
    }

    int Count() const {
        int cnt = 0;
        for (int i = 0; i < L; i++)
            cnt += bitcnt(a[i]);
        return cnt;
    }

    int MSB() const {
        for (int i = L-1; ~i; i--)
            if (a[i]) return i*K + bithigh(a[i]);
        return -1;
    }

    int LSB() const {
        for (int i = 0; i < L; i++)
            if (a[i]) return i*K + lg(a[i] & -a[i]);
        return L*K;
    }
};
