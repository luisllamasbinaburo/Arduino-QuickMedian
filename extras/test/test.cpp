#include "QuickMedianLib.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>
#define CHECK(expr) do { if (!(expr)) { std::cerr << __LINE__ << ": " #expr "\n"; std::exit(1); } } while (0)
template<class T> void check(std::vector<T> input) {
    std::vector<T> sorted = input;
    std::sort(sorted.begin(), sorted.end());
    T median = QuickMedian<T>::GetMedian(input.data(), static_cast<int>(input.size()));
    CHECK(median == sorted[(sorted.size()-1)/2]);
    std::sort(input.begin(), input.end()); CHECK(input == sorted);
}
int main() {
    CHECK(QuickMedian<int>::GetMedian(nullptr, 1) == 0);
    int item=7; CHECK(QuickMedian<int>::GetMedian(&item, 0) == 0);
    CHECK(QuickMedian<int>::GetMedian(&item, -1) == 0 && item == 7);
    check<int>({7}); check<int>({9,1}); check<int>({5,5,5,5});
    check<float>({-1.5f, .25f, 100.f, -8.f});
    std::mt19937 random(42);
    for (int n=1; n<=257; ++n) {
        std::vector<int> values(n);
        for (int iteration=0; iteration<20; ++iteration) {
            for (int& v: values) v = static_cast<int>(random()%101)-50;
            check(values);
        }
        std::sort(values.begin(),values.end()); check(values);
        std::reverse(values.begin(),values.end()); check(values);
        std::vector<double> fractions(n);
        for (double& v: fractions) v=(static_cast<int>(random()%1001)-500)/8.0;
        check(fractions);
    }
    std::cout << "QuickMedian: 5915 sorted-reference checks passed\n";
}
