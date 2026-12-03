#pragma once

#include <algorithm>
#include <expected>
#include <flat_map>
#include <iterator>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string_view>
#include <type_traits>

#include "book_database.hpp"
#include "comparators.hpp"

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    using Result = std::flat_map<std::string_view, uint32_t, Comparator>;
    if (cont.empty()) {
        return Result{};
    }

    Result authors_histogram(std::move(comp));
    for (auto &&book : cont) {
        ++authors_histogram[std::string_view(book.author)];
    }
    return authors_histogram;
}

struct GenreStats {
    double total_rating = 0.0;
    size_t count = 0;

    GenreStats &operator+=(const GenreStats &stats) noexcept {
        total_rating += stats.total_rating;
        count += stats.count;
        return *this;
    }
};

template <BookIterator It, BookSentinel<It> Sent>
auto calculateGenreRatings(It first, Sent last) {
    using Result = std::flat_map<bookdb::Genre, double, bookdb::comp::LessByGenre>;
    if (first == last) {
        return Result{};
    }

    std::flat_map<Genre, GenreStats> stats;
    std::for_each(first, last, [&stats](const auto &value) {
        stats.try_emplace(value.genre, GenreStats{0., 0}).first->second += GenreStats{value.rating, 1};
    });

    Result authors_histogram;
    for (auto &&s : stats) {
        const auto [rating, count] = s.second;
        authors_histogram.emplace(s.first, rating / count);
    }

    return authors_histogram;
}

template <BookContainerLike T>
std::expected<double, std::string> calculateAverageRating(const BookDatabase<T> &books) {
    if (books.empty()) {
        return std::unexpected("empty dadabase");
    }
    return std::accumulate(books.begin(), books.end(), 0.,
                           [](double init, const Book &value) { return init + value.rating; }) /
           books.size();
}

template <BookContainerLike T>
auto sampleRandomBooks(const BookDatabase<T> &cont, size_t num) {
    std::vector<std::reference_wrapper<const Book>> result;
    if (cont.empty()) {
        return result;
    }
    result.reserve(num);
    std::ranges::sample(cont, std::back_inserter(result), num, std::mt19937{std::random_device{}()});
    return result;
}

template <BookContainerLike T, typename Comparator>
auto getTopNBy(BookDatabase<T> &cont, size_t n, Comparator comp) {
    using Result = std::vector<std::reference_wrapper<const Book>>;
    if (cont.empty()) {
        return Result{};
    }
    std::ranges::partial_sort(cont, cont.begin() + n, comp);
    return Result{cont.begin(), std::next(cont.begin(), n)};
}

}  // namespace bookdb
