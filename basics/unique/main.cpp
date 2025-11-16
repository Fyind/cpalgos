// method 1
sort(B+1, B+n+1); //all data in B
int nm = unique(B+1, B+n+1) - B-1; // unique
for (int i = 1;i <= n; ++i) 
    int pos = lower_bound(B+1, B+nm+1, A[i].second) - B; // original value
sort(B.begin(), B.end());
int nm = unique(B.begin(), B.end()) - B.begin(); 
while (sz(B) != nm) B.pop_back();

// method 2
typedef int Tl; 
vector<int> discretize(vector<Tl> A,int l,int r) {
    vector<Tl> B;
    for (int i = l; i <= r; ++i) {
        B.push_back(A[i]);
    }
    vector<int> ret(sz(A));
    sort(B.begin(), B.end()); // all data in B
    int nm = unique(B.begin(), B.end()) - B.begin(); // unique
    for (int i = l;i <= r; ++i) 
        ret[i] = lower_bound(B.begin(), B.begin()+nm, A[i]) - B.begin() + 1;
    return ret;
}

// sorted unique with cnt
sort(A.begin(), A.end());
if (A.empty() || A[A.size()-1].first != x) A.push_back({x, 1});
else A[A.size()-1].second++;