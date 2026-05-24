#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <cstdint>

using namespace std;

class StringGenerator {
private:
    mt19937 rng;
    string alphabet;

public:
    explicit StringGenerator(uint32_t seed = 42)
        : rng(seed),
          alphabet("ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                   "abcdefghijklmnopqrstuvwxyz"
                   "0123456789"
                   "!@#%:;^&*()-.") {}

    string randomString(int minLen = 10, int maxLen = 200) {
        uniform_int_distribution<int> lenDist(minLen, maxLen);
        uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);

        int len = lenDist(rng);
        string s;
        s.reserve(len);

        for (int i = 0; i < len; ++i) {
            s.push_back(alphabet[charDist(rng)]);
        }

        return s;
    }

    vector<string> randomArray(int n, int minLen = 10, int maxLen = 200) {
        vector<string> result;
        result.reserve(n);

        for (int i = 0; i < n; ++i) {
            result.push_back(randomString(minLen, maxLen));
        }

        return result;
    }

    vector<string> reversedSortedArray(vector<string> data) {
        sort(data.begin(), data.end());
        reverse(data.begin(), data.end());
        return data;
    }

    vector<string> almostSortedArray(vector<string> data, int swapsCount = -1) {
        sort(data.begin(), data.end());

        if (data.empty()) {
            return data;
        }

        if (swapsCount < 0) {
            swapsCount = max(1, (int)data.size() / 20);
        }

        uniform_int_distribution<int> indexDist(0, (int)data.size() - 1);

        for (int i = 0; i < swapsCount; ++i) {
            int first = indexDist(rng);
            int second = indexDist(rng);
            swap(data[first], data[second]);
        }

        return data;
    }

    vector<string> commonPrefixArray(int n, int prefixLen = 50, int minSuffixLen = 1, int maxSuffixLen = 150) {
        vector<string> result;
        result.reserve(n);

        string prefix;
        prefix.reserve(prefixLen);
        uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);

        for (int i = 0; i < prefixLen; ++i) {
            prefix.push_back(alphabet[charDist(rng)]);
        }

        uniform_int_distribution<int> lenDist(minSuffixLen, maxSuffixLen);

        for (int i = 0; i < n; ++i) {
            int suffixLen = lenDist(rng);
            string s = prefix;
            s.reserve(prefixLen + suffixLen);

            for (int j = 0; j < suffixLen; ++j) {
                s.push_back(alphabet[charDist(rng)]);
            }

            result.push_back(s);
        }

        return result;
    }

    vector<string> takePrefix(const vector<string>& data, int n) const {
        n = min(n, (int)data.size());
        return vector<string>(data.begin(), data.begin() + n);
    }
};