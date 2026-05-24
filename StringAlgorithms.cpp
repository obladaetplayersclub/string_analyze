#include <algorithm>
#include <string>
#include <vector>
using namespace std;

namespace StringAlgorithms {

struct SortMetrics {
    long long charComparisons = 0;
    long long charAccesses = 0;
};

static inline int charAt(const string& s, int d, SortMetrics* metrics = nullptr) {
    if (metrics != nullptr) {
        ++metrics->charAccesses;
    }

    if (d < 0 || d >= (int)s.size()) {
        return -1;
    }

    return (unsigned char)s[d];
}

static bool lexLess(const string& a, const string& b, SortMetrics* metrics = nullptr) {
    int commonLength = min((int)a.size(), (int)b.size());

    for (int i = 0; i < commonLength; ++i) {
        if (metrics != nullptr) {
            ++metrics->charComparisons;
        }

        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];

        if (ca < cb) {
            return true;
        }

        if (ca > cb) {
            return false;
        }
    }

    return a.size() < b.size();
}

static int lcpCompare(const string& a, const string& b, int knownPrefix, int& lcp, SortMetrics* metrics = nullptr) {
    int i = max(0, knownPrefix);
    int commonLength = min((int)a.size(), (int)b.size());

    while (i < commonLength) {
        if (metrics != nullptr) {
            ++metrics->charComparisons;
        }

        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];

        if (ca < cb) {
            lcp = i;
            return -1;
        }

        if (ca > cb) {
            lcp = i;
            return 1;
        }

        ++i;
    }

    lcp = i;

    if (a.size() < b.size()) {
        return -1;
    }

    if (a.size() > b.size()) {
        return 1;
    }

    return 0;
}

static void standardQuickSortRecursive(vector<string>& a, int left, int right, SortMetrics* metrics) {
    int i = left;
    int j = right;
    string pivot = a[left + (right - left) / 2];

    while (i <= j) {
        while (lexLess(a[i], pivot, metrics)) {
            ++i;
        }

        while (lexLess(pivot, a[j], metrics)) {
            --j;
        }

        if (i <= j) {
            swap(a[i], a[j]);
            ++i;
            --j;
        }
    }

    if (left < j) {
        standardQuickSortRecursive(a, left, j, metrics);
    }

    if (i < right) {
        standardQuickSortRecursive(a, i, right, metrics);
    }
}

void standardQuickSort(vector<string>& a, SortMetrics* metrics = nullptr) {
    if (!a.empty()) {
        standardQuickSortRecursive(a, 0, (int)a.size() - 1, metrics);
    }
}

static void standardMergeSortRecursive(vector<string>& a, vector<string>& buffer, int left, int right, SortMetrics* metrics) {
    if (right - left <= 1) {
        return;
    }

    int middle = left + (right - left) / 2;

    standardMergeSortRecursive(a, buffer, left, middle, metrics);
    standardMergeSortRecursive(a, buffer, middle, right, metrics);

    int i = left;
    int j = middle;
    int k = left;

    while (i < middle && j < right) {
        if (!lexLess(a[j], a[i], metrics)) {
            buffer[k++] = a[i++];
        } else {
            buffer[k++] = a[j++];
        }
    }

    while (i < middle) {
        buffer[k++] = a[i++];
    }

    while (j < right) {
        buffer[k++] = a[j++];
    }

    for (int pos = left; pos < right; ++pos) {
        a[pos] = buffer[pos];
    }
}

void standardMergeSort(vector<string>& a, SortMetrics* metrics = nullptr) {
    vector<string> buffer(a.size());
    standardMergeSortRecursive(a, buffer, 0, (int)a.size(), metrics);
}

static void stringMergeSortRecursive(
    vector<string>& a,
    vector<int>& lcpWithPrevious,
    vector<string>& buffer,
    vector<int>& bufferLcp,
    int left,
    int right,
    SortMetrics* metrics
) {
    if (right - left <= 1) {
        if (right - left == 1) {
            lcpWithPrevious[left] = 0;
        }
        return;
    }

    int middle = left + (right - left) / 2;

    stringMergeSortRecursive(a, lcpWithPrevious, buffer, bufferLcp, left, middle, metrics);
    stringMergeSortRecursive(a, lcpWithPrevious, buffer, bufferLcp, middle, right, metrics);

    int i = left;
    int j = middle;
    int k = left;

    bool hasPreviousOutput = false;
    int lcpLeftToPrevious = 0;
    int lcpRightToPrevious = 0;

    auto putLeft = [&](int lcpToPrevious) {
        buffer[k] = a[i];
        bufferLcp[k] = hasPreviousOutput ? lcpToPrevious : 0;
        hasPreviousOutput = true;
        ++k;
        ++i;

        if (i < middle) {
            lcpLeftToPrevious = lcpWithPrevious[i];
        }
    };

    auto putRight = [&](int lcpToPrevious) {
        buffer[k] = a[j];
        bufferLcp[k] = hasPreviousOutput ? lcpToPrevious : 0;
        hasPreviousOutput = true;
        ++k;
        ++j;

        if (j < right) {
            lcpRightToPrevious = lcpWithPrevious[j];
        }
    };

    while (i < middle && j < right) {
        int comparison = 0;
        int lcpBetweenHeads = 0;

        if (!hasPreviousOutput) {
            comparison = lcpCompare(a[i], a[j], 0, lcpBetweenHeads, metrics);
        } else if (lcpLeftToPrevious > lcpRightToPrevious) {
            comparison = -1;
            lcpBetweenHeads = lcpRightToPrevious;
        } else if (lcpLeftToPrevious < lcpRightToPrevious) {
            comparison = 1;
            lcpBetweenHeads = lcpLeftToPrevious;
        } else {
            comparison = lcpCompare(a[i], a[j], lcpLeftToPrevious, lcpBetweenHeads, metrics);
        }

        if (comparison <= 0) {
            int lcpToPrevious = hasPreviousOutput ? lcpLeftToPrevious : 0;
            putLeft(lcpToPrevious);

            if (j < right) {
                lcpRightToPrevious = lcpBetweenHeads;
            }
        } else {
            int lcpToPrevious = hasPreviousOutput ? lcpRightToPrevious : 0;
            putRight(lcpToPrevious);

            if (i < middle) {
                lcpLeftToPrevious = lcpBetweenHeads;
            }
        }
    }

    while (i < middle) {
        int lcpToPrevious = hasPreviousOutput ? lcpLeftToPrevious : 0;
        putLeft(lcpToPrevious);
    }

    while (j < right) {
        int lcpToPrevious = hasPreviousOutput ? lcpRightToPrevious : 0;
        putRight(lcpToPrevious);
    }

    for (int pos = left; pos < right; ++pos) {
        a[pos] = buffer[pos];
        lcpWithPrevious[pos] = bufferLcp[pos];
    }
}

void stringMergeSort(vector<string>& a, SortMetrics* metrics = nullptr) {
    vector<string> buffer(a.size());
    vector<int> lcpWithPrevious(a.size(), 0);
    vector<int> bufferLcp(a.size(), 0);

    stringMergeSortRecursive(a, lcpWithPrevious, buffer, bufferLcp, 0, (int)a.size(), metrics);
}

static void stringQuickSortRecursive(vector<string>& a, int left, int right, int depth, SortMetrics* metrics) {
    if (left >= right) {
        return;
    }

    int lt = left;
    int gt = right;
    int i = left + 1;
    int pivot = charAt(a[left + (right - left) / 2], depth, metrics);

    swap(a[left], a[left + (right - left) / 2]);

    while (i <= gt) {
        int current = charAt(a[i], depth, metrics);

        if (metrics != nullptr) {
            ++metrics->charComparisons;
        }

        if (current < pivot) {
            swap(a[lt], a[i]);
            ++lt;
            ++i;
        } else {
            if (metrics != nullptr) {
                ++metrics->charComparisons;
            }

            if (current > pivot) {
                swap(a[i], a[gt]);
                --gt;
            } else {
                ++i;
            }
        }
    }

    stringQuickSortRecursive(a, left, lt - 1, depth, metrics);

    if (pivot >= 0) {
        stringQuickSortRecursive(a, lt, gt, depth + 1, metrics);
    }

    stringQuickSortRecursive(a, gt + 1, right, depth, metrics);
}

void stringQuickSort(vector<string>& a, SortMetrics* metrics = nullptr, int startDepth = 0) {
    if (!a.empty()) {
        stringQuickSortRecursive(a, 0, (int)a.size() - 1, startDepth, metrics);
    }
}

static void msdRadixSortRecursive(vector<string>& a, vector<string>& buffer, int left, int right, int depth, SortMetrics* metrics) {
    if (left >= right) {
        return;
    }

    const int alphabetSize = 256;

    vector<int> count(alphabetSize + 2, 0);

    for (int i = left; i <= right; ++i) {
        int c = charAt(a[i], depth, metrics) + 1;
        ++count[c + 1];
    }

    for (int c = 0; c < alphabetSize + 1; ++c) {
        count[c + 1] += count[c];
    }

    vector<int> start = count;

    for (int i = left; i <= right; ++i) {
        int c = charAt(a[i], depth, metrics) + 1;
        buffer[count[c]++] = a[i];
    }

    for (int i = left; i <= right; ++i) {
        a[i] = buffer[i - left];
    }

    for (int c = 1; c <= alphabetSize; ++c) {
        int bucketLeft = left + start[c];
        int bucketRight = left + start[c + 1] - 1;

        if (bucketLeft < bucketRight) {
            msdRadixSortRecursive(a, buffer, bucketLeft, bucketRight, depth + 1, metrics);
        }
    }
}

void msdRadixSort(vector<string>& a, SortMetrics* metrics = nullptr) {
    if (a.empty()) {
        return;
    }

    vector<string> buffer(a.size());
    msdRadixSortRecursive(a, buffer, 0, (int)a.size() - 1, 0, metrics);
}

static void msdRadixQuickSortRecursive(vector<string>& a, vector<string>& buffer, int left, int right, int depth, SortMetrics* metrics) {
    if (left >= right) {
        return;
    }

    const int alphabetPower = 75;
    const int alphabetSize = 256;

    if (right - left + 1 < alphabetPower) {
        stringQuickSortRecursive(a, left, right, depth, metrics);
        return;
    }

    vector<int> count(alphabetSize + 2, 0);

    for (int i = left; i <= right; ++i) {
        int c = charAt(a[i], depth, metrics) + 1;
        ++count[c + 1];
    }

    for (int c = 0; c < alphabetSize + 1; ++c) {
        count[c + 1] += count[c];
    }

    vector<int> start = count;

    for (int i = left; i <= right; ++i) {
        int c = charAt(a[i], depth, metrics) + 1;
        buffer[count[c]++] = a[i];
    }

    for (int i = left; i <= right; ++i) {
        a[i] = buffer[i - left];
    }

    for (int c = 1; c <= alphabetSize; ++c) {
        int bucketLeft = left + start[c];
        int bucketRight = left + start[c + 1] - 1;

        if (bucketLeft < bucketRight) {
            msdRadixQuickSortRecursive(a, buffer, bucketLeft, bucketRight, depth + 1, metrics);
        }
    }
}

void msdRadixQuickSort(vector<string>& a, SortMetrics* metrics = nullptr) {
    if (a.empty()) {
        return;
    }

    vector<string> buffer(a.size());
    msdRadixQuickSortRecursive(a, buffer, 0, (int)a.size() - 1, 0, metrics);
}

}
