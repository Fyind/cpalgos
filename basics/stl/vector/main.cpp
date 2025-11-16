vector<int> A(n+1); // set a vector of index [0,n], init with 0
vector<int> A(n+1, INT_MAX); // set a vector of index [0, n], init with 2e31 - 1
vector<vector<int>> G(n+1); // set a 2d vector
vector<vector<int>> M(n+1, vector<int>(m+1, 1)); // n*m array
A.push_back(i); // insert i to the back
A.pop_back(i); // remove the last element
A.assign(n, 1); // resize the vector to [0, n), init with 1
A.back(); // get the last element
int pos = lower_bound(A.begin(), A.end(), 3) - A.begin(); // get index of the position: A[i] >= 3
int pos = upper_bound(A.begin()+1, A.end(), 4) - A.begin(); // search for [1, end) get positon: A[i] > 3 

vector<int> B;
vector<pii> A; 
for (int i = 0;i <= sz(B); ++i) { // remove multiples
    if (A.empty() || A[A.size()-1].first != x) A.push_back({B[i], 1});
    else A[A.size()-1].second++;
}
count(a.begin(), a.end(), a[0]) == n // 判断是否都相等