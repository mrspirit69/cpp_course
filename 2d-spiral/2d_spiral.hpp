int** MakeSpiral(int n) {
  int** ans = new int*[n];
  for (int i = 0; i < n; i++) {
    ans[i] = new int[n];
  }
  int cnt = 0;
  int l = 0;
  int r = n - 1;
  while (cnt < n * n) {
    for (int i = l; i <= r; ++i) {
      ans[l][i] = ++cnt;
    }
    for (int i = l + 1; cnt < n * n && i <= r; ++i) {
      ans[i][r] = ++cnt;
    }
    for (int i = r - 1; cnt < n * n && i >= l; --i) {
      ans[r][i] = ++cnt;
    }
    for (int i = r - 1; cnt < n * n && i > l; --i) {
      ans[i][l] = ++cnt;
    }
    l++;
    r--;
  }
  return ans;
}