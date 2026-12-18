#include "vectorforge/flat_index.hpp"
#include <algorithm>
#include <cmath>
#include <queue>
#include <stdexcept>

namespace vectorforge {
static_assert(sizeof(float) == 4);

namespace {
void validate(Vector values, std::size_t dimension) {
    if (values.size() != dimension) throw std::invalid_argument("dimension mismatch");
    for (float value : values)
        if (!std::isfinite(value)) throw std::invalid_argument("nonfinite value");
}

double norm(Vector values) {
    double sum = 0;
    for (double value : values) sum += value * value;
    if (sum == 0) throw std::invalid_argument("cosine requires nonzero vectors");
    return std::sqrt(sum);
}

double squared_l2(Vector a, Vector b) {
    double sum = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        double delta = static_cast<double>(a[i]) - b[i];
        sum += delta * delta;
    }
    return sum;
}

double cosine_distance(Vector a, Vector b, double query_norm) {
    double dot = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        dot += static_cast<double>(a[i]) * b[i];
    return 1.0 - std::clamp(dot / (query_norm * norm(b)), -1.0, 1.0);
}
}

VectorStore::VectorStore(std::size_t dimension) : dimension_(dimension) {
    if (!dimension) throw std::invalid_argument("zero dimension");
}

void VectorStore::add(VectorId id, Vector values) {
    validate(values, dimension_);
    if (seen_.contains(id)) throw std::invalid_argument("duplicate ID");
    // The source may itself be a view into this store.
    std::vector<float> copy(values.begin(), values.end());
    data_.insert(data_.end(), copy.begin(), copy.end());
    ids_.push_back(id);
    seen_.insert(id);
}

Vector VectorStore::at(std::size_t i) const {
    if (i >= size()) throw std::out_of_range("vector index");
    return Vector(data_).subspan(i * dimension_, dimension_);
}

std::vector<SearchResult> FlatIndex::search(Vector query, std::int64_t k, Metric metric) const {
    if (k <= 0) throw std::invalid_argument("K must be positive");
    validate(query, store_.dimension());
    const double query_norm = metric == Metric::Cosine ? norm(query) : 0;
    std::priority_queue<SearchResult> best;
    for (std::size_t i = 0; i < store_.size(); ++i) {
        const auto row = store_.at(i);
        double distance = metric == Metric::Cosine
            ? cosine_distance(query, row, query_norm) : squared_l2(query, row);
        SearchResult candidate{distance, store_.id(i)};
        if (best.size() < static_cast<std::uint64_t>(k)) best.push(candidate);
        else if (candidate < best.top()) {
            best.pop();
            best.push(candidate);
        }
    }
    std::vector<SearchResult> results(best.size());
    for (auto it = results.rbegin(); it != results.rend(); ++it) {
        *it = best.top();
        best.pop();
    }
    return results;
}
}
