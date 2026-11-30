#pragma once

#include "book.hpp"

#include <string>
#include <string_view>

namespace bookdb {

struct TransparentStringLess {
    using is_transparent = void;

    bool operator()(const std::string &lhs, const std::string &rhs) const noexcept { return lhs < rhs; }
    bool operator()(std::string_view lhs, const std::string &rhs) const noexcept { return lhs < rhs; }
    bool operator()(const std::string &lhs, std::string_view rhs) const noexcept { return lhs < rhs; }
    bool operator()(std::string_view lhs, std::string_view rhs) const noexcept { return lhs < rhs; }
};

struct TransparentStringEqual {
    using is_transparent = void;

    constexpr bool operator()(const Book &lhs, const Book &rhs) const { return lhs == rhs; }

    constexpr bool operator()(const Book &lhs, std::string_view author) const { return lhs.author == author; }
    constexpr bool operator()(std::string_view author, const Book &rhs) const { return !operator()(rhs, author); }
};

struct TransparentStringHash {
    using is_transparent = void;

    // гетерогенное получение хеша
    std::size_t operator()(std::string author) const { return std::hash<std::string>{}(author); }
    std::size_t operator()(std::string_view author) const { return std::hash<std::string_view>{}(author); }
};

}  // namespace bookdb
