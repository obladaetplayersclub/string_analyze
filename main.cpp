#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

#include "StringGenerator.cpp"
#include "StringSortTester.cpp"

int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int repeats = 5;

    if (argc >= 2) {
        repeats = max(1, atoi(argv[1]));
    }

    const int maxN = 3000;

    StringGenerator generator(42);

    vector<string> randomMax = generator.randomArray(maxN);
    vector<string> reversedMax = generator.reversedSortedArray(randomMax);
    vector<string> almostSortedMax = generator.almostSortedArray(randomMax);
    vector<string> commonPrefixMax = generator.commonPrefixArray(maxN, 60);

    map<string, vector<string>> datasets;
    datasets["random"] = randomMax;
    datasets["reversed_sorted"] = reversedMax;
    datasets["almost_sorted"] = almostSortedMax;
    datasets["common_prefix"] = commonPrefixMax;

    StringSortTester tester;
    tester.runAndSaveCsv(datasets, "results.csv", 100, maxN, 100, repeats);

    cout << "Сделано. Результаты сохранены в results.csv\n";
    return 0;
}
