#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

#include "StringAlgorithms.cpp"

class StringSortTester {
private:
    using SortFunction = function<void(vector<string>&, StringAlgorithms::SortMetrics*)>;

    struct AlgorithmInfo {
        string name;
        SortFunction sortFunction;
    };

    vector<AlgorithmInfo> algorithms;

    static string csvEscape(const string& value) {
        bool needQuotes = false;

        for (char c : value) {
            if (c == ',' || c == '"' || c == '\n') {
                needQuotes = true;
                break;
            }
        }

        if (!needQuotes) {
            return value;
        }

        string escaped = "\"";

        for (char c : value) {
            if (c == '"') {
                escaped += "\"\"";
            } else {
                escaped += c;
            }
        }

        escaped += "\"";
        return escaped;
    }

public:
    StringSortTester() {
        algorithms.push_back({"standard_quicksort", StringAlgorithms::standardQuickSort});
        algorithms.push_back({"standard_mergesort", StringAlgorithms::standardMergeSort});
        algorithms.push_back({"string_quicksort", [](vector<string>& a, StringAlgorithms::SortMetrics* m) {
            StringAlgorithms::stringQuickSort(a, m);
        }});
        algorithms.push_back({"string_mergesort_lcp", StringAlgorithms::stringMergeSort});
        algorithms.push_back({"msd_radix_sort", StringAlgorithms::msdRadixSort});
        algorithms.push_back({"msd_radix_quick_sort", StringAlgorithms::msdRadixQuickSort});
    }

    void runAndSaveCsv(
        const map<string, vector<string>>& preparedMaxArrays,
        const string& outputPath,
        int minN = 100,
        int maxN = 3000,
        int step = 100,
        int repeats = 10
    ) {
        ofstream out(outputPath);

        out << "algorithm,data_type,n,repeat,time_microseconds,char_comparisons,char_accesses\n";

        for (const auto& [dataType, maxArray] : preparedMaxArrays) {
            for (int n = minN; n <= maxN; n += step) {
                vector<string> source(maxArray.begin(), maxArray.begin() + min(n, (int)maxArray.size()));

                for (const AlgorithmInfo& algorithm : algorithms) {
                    for (int repeat = 1; repeat <= repeats; ++repeat) {
                        vector<string> dataForTime = source;
                        auto start = chrono::high_resolution_clock::now();
                        algorithm.sortFunction(dataForTime, nullptr);
                        auto finish = chrono::high_resolution_clock::now();
                        long long microseconds =
                            chrono::duration_cast<chrono::microseconds>(finish - start).count();
                        if (!is_sorted(dataForTime.begin(), dataForTime.end())) {
                            cerr << "ERROR: algorithm " << algorithm.name
                                << " failed on time run, data_type=" << dataType
                                << ", n=" << n << '\n';
                            exit(1);
                        }
                        vector<string> dataForMetrics = source;
                        StringAlgorithms::SortMetrics metrics;
                        algorithm.sortFunction(dataForMetrics, &metrics);
                        if (!is_sorted(dataForMetrics.begin(), dataForMetrics.end())) {
                            cerr << "ERROR: algorithm " << algorithm.name
                                << " failed on metrics run, data_type=" << dataType
                                << ", n=" << n << '\n';
                            exit(1);
                        }
                        out << csvEscape(algorithm.name) << ','
                            << csvEscape(dataType) << ','
                            << n << ','
                            << repeat << ','
                            << microseconds << ','
                            << metrics.charComparisons << ','
                            << metrics.charAccesses << '\n';
                    }
                }
            }
        }
    }
};
