#pragma once

#include <concepts>
#include <iterator>
#include <type_traits>
#include <utility>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookContainerLike = std::ranges::bidirectional_range<T> && std::same_as<std::ranges::range_value_t<T>, Book>;

template <typename T>
concept BookIterator = std::bidirectional_iterator<T> && std::same_as<std::iter_value_t<T>, Book>;

template <typename S, typename I>
concept BookSentinel = BookIterator<I> && std::sentinel_for<S, I>;

template <typename P>
concept BookPredicate = std::predicate<P, const Book &>;

template <typename C>
concept BookComparator = std::predicate<C, const Book &, const Book &>;

}  // namespace bookdb