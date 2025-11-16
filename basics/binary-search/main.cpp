L = 1; R = n-1;
while (L < R) {
    M = (L + R)/2 + 1;
    if (check()) L = M;
    else R = M-1;
}