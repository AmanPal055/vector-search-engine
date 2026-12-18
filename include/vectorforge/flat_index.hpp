#pragma once
#include <compare>
#include <cstdint>
#include <span>
#include <unordered_set>
#include <vector>

namespace vectorforge {
using VectorId = std::uint64_t;
using Vector = std::span<const float>;
enum class Metric { SquaredL2, Cosine };

struct SearchResult {
    double distance;
    VectorId id;
    auto operator<=>(const SearchResult&) const = default;
};

class VectorStore {
public:
    explicit VectorStore(std::size_t dimension);
    void add(VectorId id, Vector values);
    std::size_t dimension() const { return dimension_; }
    std::size_t size() const { return ids_.size(); }
    VectorId id(std::size_t i) const { return ids_.at(i); }
    Vector at(std::size_t i) const;
private:
    std::size_t dimension_;
    std::vector<float> data_;
    std::vector<VectorId> ids_;
    std::unordered_set<VectorId> seen_;
};

class FlatIndex {
public:
    explicit FlatIndex(const VectorStore& store) : store_(store) {}
    FlatIndex(VectorStore&&) = delete;
    std::vector<SearchResult> search(Vector query, std::int64_t k, Metric metric) const;
private:
    const VectorStore& store_;
};
}
