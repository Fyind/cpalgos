int r = 0;
ll ans = 0;  
for (int l = 1;l <= n; ++l) {
    while (r <= n && !good()) {
        r++;
        q.push(A[r]);
    }
    if (r <= n)
        ans += n-r+1;  // [l,r] good
    q.pop();
}

//version2
int r = 0;
ll ans = 0;  
for (int l = 1;l <= n; ++l) {
    while (r <= n && good()) {
        r++;
        q.push(A[r]);
    }
    ans += r - l;  // [l,r-1] good
    q.pop();
}