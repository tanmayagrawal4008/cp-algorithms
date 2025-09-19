#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long
#define ip(a, n)               \
    for (ll i = 0; i < n; i++) \
    {                          \
        cin >> a[i];           \
    }
#define op(a, n)               \
    for (ll i = 0; i < n; i++) \
    {                          \
        cout << a[i] << " ";   \
    }
#define pb push_back
#define vi vector<int>
#define vb vector<bool>
#define vvi vector<vi>
#define vvvi vector<vvi>
#define vs vector<string>
#define mii map<int, int>
#define mivi map<int, vector<int>>
#define pii pair<int, int>
#define vpii vector<pii>
#define vvpii vector<vpii>
#define sy cout << "YES"
#define sn cout << "NO"
#define srt(a) sort(a.begin(), a.end())
#define rev(a) reverse(a.begin(), a.end())

// ll mod = 998244353;

ll mod = 1e9 + 7;

int function0_for_tree_diameter(int u, int p, vvi &adj, vi &b, vi &par)
{

    vi g;
    int c = 0;
    par[u] = p;
    for (auto v : adj[u])
    {
        if (v != p)
        {
            int h = function0_for_tree_diameter(v, u, adj, b, par);
            g.pb(h);
            c++;
        }
    }
    if (c == 0)
    {
        b[u] = 0;
        return 1;
    }
    if (c == 1)
    {
        b[u] = g[0];
        return g[0] + 1;
    }
    srt(g);
    b[u] = g[c - 1] + g[c - 2];
    return g[c - 1] + 1;
}
int function1_for_tree_diameter(int u, vvi &adj, pii &d, int dist, vi &par)
{
    int c = 0;

    for (int v : adj[u])
    {
        if (v != par[u])
        {
            function1_for_tree_diameter(v, adj, d, dist + 1, par);
            c++;
        }
    }
    if (c == 0)
    {
        if (d.first <= dist)
        {
            d.first = dist;
            d.second = u;
        }
    }
}
int function2_for_tree_diameter(int u,int p,  vvi &adj, int &g, vi &dia, int dist)
{
    dia.pb(u);
    if (dist == g)
    {
        return 1;
    }
    for (int v : adj[u])
    {
        if (v != p)
        {

            int k = function2_for_tree_diameter(v, u, adj, g,  dia, dist + 1);
            if (k == 1)
                return 1;
        }
    }
    dia.pop_back();
    return 0;
}
vi tree_diameter(int n, vvi &adj)
{
   
    vi b(n + 1, 0);
    vi par(n + 1, 0);
    int ans = 0;
    function0_for_tree_diameter(1, 1, adj, b, par);
    int g = 0;
    int el = -1;
    for (int i = 1; i <= n; i++)
    {
        if (b[i] > g)
        {
            el = i;
            g = b[i];
        }
    }
    pii d = {0, 0};
    function1_for_tree_diameter(el, adj, d, 0, par);
    vi dia;
    function2_for_tree_diameter(d.second, d.second, adj, g, dia, 0);
    return dia;
}

int32_t main()
{
    // the tree_diameter  funtion gives you the diameter of the tree , the sequence is from a leaf node to an another leaf node
    // length of diameter = size of diameter array - 1;
    // you have to pass the adj and number of nodes to the tree_diameter function , it returns the diameter array
    int n;
    cin >> n;
    vvi adj(n + 1);
    for (int i = 2; i <= n; i++)
    {
        int x, y;
        cin >> x >> y;
        adj[x].pb(y);
        adj[y].pb(x);
    }
    vi diameter = tree_diameter(n, adj); // this is the diameter array 
    for(int i : diameter)
    {
        cout<<i<<" ";
    }
    return 1;

}