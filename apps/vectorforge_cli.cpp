#include "vectorforge/flat_index.hpp"
#include <iomanip>
#include <iostream>

int main() {
    using namespace vectorforge;
    VectorStore store(2);
    const float a[]{1, 0}, b[]{0, 1}, c[]{0.8f, 0.2f};
    store.add(1, a);
    store.add(2, b);
    store.add(3, c);
    FlatIndex index(store);
    std::cout << std::fixed << std::setprecision(6);
    for (auto metric : {Metric::SquaredL2, Metric::Cosine}) {
        std::cout << (metric == Metric::SquaredL2 ? "Squared L2" : "Cosine distance") << '\n';
        for (auto hit : index.search(a, 2, metric))
            std::cout << "ABC"[hit.id - 1] << ' ' << hit.distance << '\n';
    }
}
