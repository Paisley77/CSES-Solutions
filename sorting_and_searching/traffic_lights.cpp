#include <iostream>
#include <set>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int x, n;
    std::cin >> x >> n;
    std::set<int> lights = {0, x};
    std::multiset<int> lengths = {x};
    for (int i = 0; i < n; ++i)
    {
        int p;
        std::cin >> p;
        auto it = lights.lower_bound(p);
        int r = *it;
        int l = *(std::prev(it));
        lights.insert(p);
        lengths.erase(lengths.find(r - l));
        lengths.insert(r - p);
        lengths.insert(p - l);
        std::cout << *lengths.rbegin() << ' ';
    }
    return 0;
}