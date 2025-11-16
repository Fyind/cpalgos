set<int> s;
set<int, greater<>> s; // form big to small
multiset<int> ms; // support for multiple values
*s.begin() // first elem
*s.rbegin() // last elem
*(--s.end()) // last elem
s.erase(v); // erase all v
s.erase(s.find(v)); // erase one of v
auto iter = s.upper_bound(v);
if (iter != end()) {
    cout << (*++iter); // successor
    cout << (next(iter));
}
auto iter = s.lower_bound(v);
if (iter != s.begin()) {
    cout << (*(--iter)); // predecessor
    cout << (*prev(iter));
}
if (s.find(v) != s.end()) {
    cout << *(s.find(v)); // successful find 
}
for (auto v : s) {
    cout << v; // output in sorted order
}