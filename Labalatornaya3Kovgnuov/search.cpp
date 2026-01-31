#include "search.h"
#include <queue>
#include <algorithm>

void acInit(AhoCorasick& ac) {
    ac.trie.clear();
    ac.trie.resize(1);
    ac.trie[0].next.assign(256, -1);
    ac.trie[0].link = 0;
    ac.trie[0].output.clear();

    ac.patterns.clear();
}

void acAddPattern(AhoCorasick& ac, const std::string& pattern) {
    int node = 0;
    for (char ch : pattern) {
        unsigned char c = ch;
        if (ac.trie[node].next[c] == -1) {
            ac.trie[node].next[c] = static_cast<int>(ac.trie.size());
            ac.trie.push_back({ std::vector<int>(256, -1), 0, {} });
        }
        node = ac.trie[node].next[c];
    }
    ac.trie[node].output.push_back(static_cast<int>(ac.patterns.size()));
    ac.patterns.push_back(pattern);
}

void acBuild(AhoCorasick& ac) {
    std::queue<int> q;
    ac.trie[0].link = 0;
    for (int c = 0; c < 256; ++c) {
        int nextNode = ac.trie[0].next[c];
        if (nextNode != -1) {
            ac.trie[nextNode].link = 0;
            q.push(nextNode);
        }
        else ac.trie[0].next[c] = 0;
    }

    while (!q.empty()) {
        int node = q.front(); q.pop();
        for (int c = 0; c < 256; ++c) {
            int child = ac.trie[node].next[c];
            if (child != -1) {
                int link = ac.trie[node].link;
                while (ac.trie[link].next[c] == -1) link = ac.trie[link].link;
                ac.trie[child].link = ac.trie[link].next[c];
                ac.trie[child].output.insert(
                    ac.trie[child].output.end(),
                    ac.trie[ac.trie[child].link].output.begin(),
                    ac.trie[ac.trie[child].link].output.end()
                );
                q.push(child);
            }
        }
    }
}

int acCount(const AhoCorasick& ac, const std::string& fio, const std::string& text) {
    std::vector<int> counts(ac.patterns.size(), 0);
    int node = 0;

    auto process = [&](const std::string& field) {
        for (char ch : field) {
            unsigned char c = ch;
            while (ac.trie[node].next[c] == -1) node = ac.trie[node].link;
            node = ac.trie[node].next[c];
            for (int idx : ac.trie[node].output) {
                counts[idx]++;
                if (counts[idx] > 1) return;
            }
        }
        };

    process(fio);
    process(text);

    for (int c : counts) if (c > 1) return 0;

    int uniqueCount = 0;
    for (int c : counts) if (c > 0) ++uniqueCount;

    return uniqueCount;
}



void bmInit(BM& bm, const std::string& pattern) {
    bm.pattern = pattern;
    bm.badChar.assign(256, -1);
    bm.goodSuffix.clear();
}

void bmBuild(BM& bm) {
    int m = static_cast<int>(bm.pattern.size());
    for (int i = 0; i < m; ++i) bm.badChar[(unsigned char)bm.pattern[i]] = i;

    bm.goodSuffix.assign(m, m);
    std::vector<int> borderPos(m + 1);
    int i = m, j = m + 1;
    borderPos[i] = j;

    while (i > 0) {
        while (j <= m && bm.pattern[i - 1] != bm.pattern[j - 1]) {
            if (bm.goodSuffix[j - 1] == m)
                bm.goodSuffix[j - 1] = j - i;
            j = borderPos[j];
        }
        --i; --j;
        borderPos[i] = j;
    }

    j = borderPos[0];
    for (i = 0; i < m; ++i) {
        if (bm.goodSuffix[i] == m) bm.goodSuffix[i] = j;
        if (i == j) j = borderPos[j];
    }
}

int countBM(const std::string& text, const BM& bm) {
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(bm.pattern.size());
    if (m == 0) return 0;

    int count = 0;
    int s = 0;

    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && bm.pattern[j] == text[s + j]) --j;

        if (j < 0) {
            ++count;
            s += bm.goodSuffix[0];
        }
        else {
            unsigned char c = text[s + j];
            int bcShift = j - bm.badChar[c];
            int gsShift = bm.goodSuffix[j];
            s += std::max(1, std::max(bcShift, gsShift));
        }
    }
    return count;
}
