#pragma once

#include "book.hpp"

namespace bookdb::comp {

struct LessByAuthor {
    std::string_view author;
    constexpr bool operator()(const Book &lhs, const Book &rhs) const noexcept { return lhs.author < rhs.author; }
};

struct LessByTitle {
    constexpr bool operator()(const Book &lhs, const Book &rhs) const noexcept { return lhs.title < rhs.title; }
};

struct LessByYear {
    constexpr bool operator()(const Book &lhs, const Book &rhs) const noexcept { return lhs.year < rhs.year; }
};

struct LessByGenre {
    constexpr bool operator()(Genre lhs, Genre rhs) const noexcept { return lhs < rhs; }
    constexpr bool operator()(const Book &lhs, const Book &rhs) const noexcept { return lhs.genre < rhs.genre; }
};

struct LessByRating {
    constexpr bool operator()(const Book &lhs, const Book &rhs) const noexcept { return rhs.rating < lhs.rating; }
};

struct LessByReadCount {
    constexpr bool operator()(const Book &lhs, const Book &rhs) const noexcept {
        return lhs.read_count < rhs.read_count;
    }
};

}  // namespace bookdb::comp