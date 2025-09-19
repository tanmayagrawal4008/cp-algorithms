#include <bits/stdc++.h>
using namespace std;
int ncr(int n, int r)
{
    int ans = 1;
    if (n < r)
        return 0LL;
    for (int i = 0; i < r; i++)
    {
        ans = (ans * (n - i));
        ans = (ans / (i + 1));
    }
    return ans;
}
int small_num_with_k_set_bits(string &s, int &n, int k)
{
    int i = 0;
    int ans = 0;
    while (i >= 0)
    {
        while (i >= 0 && s[i] == '0')
        {
            i--;
        }
        if (i == -1)
        {
            break;
        }
        else
        {
            ans = ans + ncr(i, k);
            i--;
            k--;
        }
        if (k < 0)
        {
            break;
        }
    }
    if (k == 0)
    {
        ans++;
    }
    return ans;
}
int32_t main()
{
    // this function gives you the number of smaller of equal strings that contains k set bits 
    // you have to pass the binary string representation
    // index 0 is lsb;
    int k;
    cin >> k;
    // k is the number of set bits
    string s;
    cin >> s;
    int n = s.size();
    int ans = small_num_with_k_set_bits(s, n, k);
    cout << ans << endl;
    return 0;
}



