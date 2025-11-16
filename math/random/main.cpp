template <class T>
T randint(T l, T r = 0) {
    static mt19937 eng(chrono::steady_clock::now().time_since_epoch().count());
    if (l > r)
        swap(l, r);
    uniform_int_distribution<T> dis(l, r);
    return dis(eng);
}