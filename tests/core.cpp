#include "vectorforge/flat_index.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>

void rejects(auto action) {
    try { action(); }
    catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("invalid input accepted");
}

int main() {
    using namespace vectorforge;
    constexpr auto l2 = Metric::SquaredL2;
    constexpr auto cosine = Metric::Cosine;
    const float a[]{1, 0}, b[]{0, 1}, c[]{0.8f, 0.2f}, zero[]{0, 0}, short_row[]{1};
    const float nan[]{0, std::numeric_limits<float>::quiet_NaN()};
    const float inf[]{std::numeric_limits<float>::infinity(), 0};
    rejects([] { VectorStore(0); });
    VectorStore store(2);
    FlatIndex index(store);
    if (!index.search(a, 2, l2).empty()) return 1;
    rejects([&] { index.search(zero, 1, cosine); });
    store.add(8, b);
    store.add(7, c);
    store.add(6, a);
    rejects([&] { store.add(8, c); });
    rejects([&] { store.add(4, short_row); });
    rejects([&] { store.add(4, nan); });
    rejects([&] { index.search(inf, 2, l2); });
    rejects([&] { index.search(short_row, 2, cosine); });
    rejects([&] { index.search(a, 0, l2); });
    rejects([&] { index.search(a, -1, l2); });
    for (auto metric : {l2, cosine}) {
        auto hits = index.search(a, 9, metric);
        if (hits.size() != 3 || hits[0].id != 6 || hits[0].distance != 0 ||
            hits[1].id != 7 || hits[2].id != 8) return 2;
        double expected = metric == l2 ? 0.08 : 1 - 4 / std::sqrt(17.0);
        if (std::abs(hits[1].distance - expected) > 1e-6) return 3;
    }
    store.add(2, store.at(2));
    if (index.search(a, 1, l2).at(0).id != 2) return 4;
    store.add(1, zero);
    rejects([&] { index.search(a, 2, cosine); });
    if (index.search(zero, 1, l2).at(0).id != 1) return 5;
}
