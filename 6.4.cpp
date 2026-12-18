#include <iostream>
#include <vector>
#include <set>
#include <limits>

bool ReadClause(std::set<int>& clause) {
    int v;
    while (std::cin >> v) {
        if (v == 0) return true;
        if (v == std::numeric_limits<int>::min()) return false;
        clause.insert(v);
    }
    return false;
}

bool Check(const std::set<int>& a, const std::set<int>& b,
           int p, const std::set<int>& expected) {
    if (p == 0 || p == std::numeric_limits<int>::min()) return false;
    if (a.count(p) == 0 || b.count(-p) == 0) return false;

    std::set<int> r;
    for (int v : a) {
        if (v != p) r.insert(v);
    }
    for (int v : b) {
        if (v != -p) r.insert(v);
    }
    return r == expected;
}

int main() {
    int n, m;
    if (!(std::cin >> n >> m) || n < 0 || m < 0) return 1;

    std::vector<std::set<int>> clauses(1);
    std::vector<bool> valid(1, false);
    for (int i = 0; i < n; ++i) {
        std::set<int> c;
        if (!ReadClause(c)) return 1;
        clauses.push_back(c);
        valid.push_back(true);
    }

    bool correct = true;
    for (int i = 0; i < m; ++i) {
        int a, b, p;
        std::set<int> c;
        if (!(std::cin >> a >> b >> p) || !ReadClause(c)) return 1;

        int k = n + i + 1;
        bool ok = a > 0 && a < k && b > 0 && b < k;
        if (ok) {
            ok = valid[a] && valid[b] && Check(clauses[a], clauses[b], p, c);
        }

        std::cout << k << ": " << (ok ? "OK" : "INVALID") << '\n';
        clauses.push_back(c);
        valid.push_back(ok);
        if (!ok) correct = false;
    }

    if (correct && clauses.size() > 1 && clauses.back().empty()) {
        std::cout << "PROOF VALID\n";
    } else {
        std::cout << "PROOF INVALID\n";
    }
    return 0;
}

