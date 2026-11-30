#pragma once

#include <print>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    // Type aliases
    using value_type = typename BookContainer::value_type;
    using size_type = typename BookContainer::size_type;
    using difference_type = typename BookContainer::difference_type;
    using reference = typename BookContainer::reference;
    using const_reference = typename BookContainer::const_reference;
    using pointer = typename BookContainer::pointer;
    using const_pointer = typename BookContainer::const_pointer;
    using iterator = typename BookContainer::iterator;
    using const_iterator = typename BookContainer::const_iterator;
    using reverse_iterator = typename BookContainer::reverse_iterator;
    using const_reverse_iterator = typename BookContainer::const_reverse_iterator;
    using AuthorContainer = std::unordered_set<std::string, TransparentStringHash>;

    BookDatabase() = default;
    BookDatabase(std::initializer_list<Book> list) : books_(list.begin(), list.end()) {
        for (auto &book : books_) {
            UpdateBookAuthor(book);
        }
    }

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    // Standard container interface methods
    constexpr iterator begin() noexcept { return books_.begin(); }
    constexpr const_iterator begin() const noexcept { return books_.begin(); }
    constexpr const_iterator cbegin() const noexcept { return books_.cbegin(); }

    constexpr iterator end() noexcept { return books_.end(); }
    constexpr const_iterator end() const noexcept { return books_.end(); }
    constexpr const_iterator cend() const noexcept { return books_.cend(); }

    constexpr reverse_iterator rbegin() noexcept { return books_.rbegin(); }
    constexpr const_reverse_iterator rbegin() const noexcept { return books_.rbegin(); }
    constexpr const_reverse_iterator crbegin() const noexcept { return books_.crbegin(); }

    constexpr reverse_iterator rend() noexcept { return books_.rend(); }
    constexpr const_reverse_iterator rend() const noexcept { return books_.rend(); }
    constexpr const_reverse_iterator crend() const noexcept { return books_.crend(); }

    constexpr bool empty() const noexcept { return books_.empty(); }
    constexpr size_type size() const noexcept { return books_.size(); }

    // Ваш код здесь
    void PushBack(const Book &book) {
        books_.push_back(book);
        UpdateBookAuthor(books_.back());
    }
    void PushBack(Book &&book) {
        books_.push_back(std::move(book));
        UpdateBookAuthor(books_.back());
    }

    template <typename... Args>
        requires std::constructible_from<Book, Args...>
    void EmplaceBack(Args &&...args) {
        UpdateBookAuthor(books_.emplace_back((std::forward<Args>(args))...));
    }

    std::span<Book> GetBooks() { return books_; }
    std::span<const Book> GetBooks() const { return books_; }

    AuthorContainer &GetAuthors() { return authors_; }
    const AuthorContainer &GetAuthors() const { return authors_; }

private:
    void UpdateBookAuthor(auto &book) {
        if (auto [it, success] = authors_.emplace(book.author); success) {
            book.author = *it;
        } else {
            auto it_f = authors_.find(static_cast<std::string>(book.author));
            book.author = *it_f;
        }
    };

    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {

        // Раскомментируйте, когда bookdb::BookDatabase поддержит интерфейсы, доступные стандартным контейнерам
        // (size/begin/...)

        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.GetBooks()) {
            format_to(fc.out(), "- {}\n", book);
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.GetAuthors()) {
            format_to(fc.out(), "- {}\n", author);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
