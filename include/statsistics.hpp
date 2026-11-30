#pragma once

#include <algorithm>
#include <flat_map>
#include <iterator>
#include <numeric>
#include <expected>
#include <random>
#include <stdexcept>
#include <string_view>

#include "book_database.hpp"
#include "comparators.hpp"

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    using Result = std::flat_map<std::string_view, uint32_t, Comparator>;
    if (cont.empty()) {
        return Result{};
    }

    std::vector<std::string_view> authors;
    authors.reserve(cont.size());
    for (auto &&book : cont) {
        authors.push_back(book.author);
    }
    std::sort(authors.begin(), authors.end(), comp);

    std::vector<uint32_t> counts;
    counts.reserve(authors.size());
    std::vector<std::string_view> unique_authors;
    unique_authors.reserve(authors.size());

    unique_authors.push_back(authors.front());
    counts.push_back(1);
    for (auto it = std::next(authors.begin()); it != authors.end(); ++it) {
        if (comp(unique_authors.back(), *it)) {
            unique_authors.push_back(*it);
            counts.push_back(1);
        } else {
            ++counts.back();
        }
    }

    return Result(std::sorted_unique, std::move(unique_authors), std::move(counts), std::move(comp));
}

template <BookIterator It, BookSentinel<It> Sent>
auto calculateGenreRatings(It first, Sent last) {
    using Result = std::flat_map<bookdb::Genre, double, bookdb::comp::LessByGenre>;
    if (first == last) {
        return Result{};
    }

    std::vector<std::pair<bookdb::Genre, double>> genre_ratings;
    genre_ratings.reserve(std::distance(first, last));
    std::transform(first, last, std::back_inserter(genre_ratings),
                   [](const auto &book) { return std::make_pair(book.genre, book.rating); });
    std::sort(genre_ratings.begin(), genre_ratings.end(),
              [](const auto &lhs, const auto &rhs) { return lhs.first < rhs.first; });

    std::vector<bookdb::Genre> genre;
    genre.reserve(genre_ratings.size());
    std::vector<double> ratings;
    ratings.reserve(genre_ratings.size());
    for (auto chunk : genre_ratings | std::views::chunk_by(
                                          [](const auto &lhs, const auto &rhs) { return lhs.first == rhs.first; })) {
        genre.push_back(chunk.front().first);
        ratings.push_back(std::accumulate(chunk.begin(), chunk.end(), 0.,
                                          [](double init, const auto &value) { return init + value.second; }) /
                          chunk.size());
    }
    return Result(std::sorted_unique, std::move(genre), std::move(ratings));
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
