stack<pii> s; // type <int,int>  arr: A[i]
for (int i = 1;i <= n; ++i) { // for n .. 1 (on the left)
    if (s.empty() || A[i] <= s.top().first) s.push({A[i], i});
    else { //  greater elem: <= ,smaller elem: >= 
        // greater elem: < , smaller elem >
        while (!s.empty() && s.top().first < A[i]) {
            bigr[s.top().second] = i;
            s.pop();
        } 
        s.push({A[i], i});
    }
}