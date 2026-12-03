#pragma once

#include <algorithm>
#include <format>
#include <iterator>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace bookdb {

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Unknown };

// Ваш код для constexpr преобразования строк в enum::Genre и наоборот здесь

constexpr std::string StrTolower(std::string_view s) {
    std::string s_lower_case;
    s_lower_case.reserve(s.size());
    std::transform(s.begin(), s.end(), s_lower_case.begin(), [](unsigned char c) { return std::tolower(c); });
    return s_lower_case;
}

constexpr Genre GenreFromString(std::string_view s) {
    // Ваш код здесь
    static const std::array<std::string_view, 5> string_genre{"biography", "fiction", "mystery", "nonfiction", "scifi"};
    static const std::array<Genre, 5> genre{
        Genre::Biography, Genre::Fiction, Genre::Mystery, Genre::NonFiction, Genre::SciFi,
    };

    const std::string s_lower_case = StrTolower(s);
    if (auto it = std::lower_bound(string_genre.begin(), string_genre.end(), s_lower_case); *it == s_lower_case) {
        return genre[std::distance(string_genre.begin(), it)];
    }

    return Genre::Unknown;
}

// Реализуйте два constexpr-конструктора класса Book, принимающих Genre как в виде строки, так и в виде enum.

struct Book {
    // string_view для экономии памяти, чтобы ссылаться на оригинальную строку, хранящуюся в другом контейнере
    std::string_view author;
    std::string title;
    int year;
    Genre genre;
    double rating;
    int read_count;

    // Ваш код для конструкторов здесь
    constexpr Book(std::string title, std::string_view author, int year, Genre genre, double rating, int read_count)
        : author(author), title(title), year(year), genre(genre), rating(rating), read_count(read_count) {};

    constexpr Book(std::string title, std::string_view author, int year, std::string_view genre, double rating,
                   int read_count)
        : author(author), title(title), year(year), genre(GenreFromString(genre)), rating(rating),
          read_count(read_count) {};

    auto constexpr operator<=>(const Book &other) const = default;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        std::string genre_str;

        // clang-format off
        using bookdb::Genre;
        switch (g) {
            case Genre::Fiction:    genre_str = "Fiction"; break;
            case Genre::Mystery:    genre_str = "Mystery"; break;
            case Genre::NonFiction: genre_str = "NonFiction"; break;
            case Genre::SciFi:      genre_str = "SciFi"; break;
            case Genre::Biography:  genre_str = "Biography"; break;
            case Genre::Unknown:    genre_str = "Unknown"; break;
            default:
                throw logic_error{"Unsupported bookdb::Genre"};
            }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book b, FormatContext &fc) const {
        return format_to(fc.out(), "Title: \"{}\"; Author: \"{}\"; Year: {}; Genre: \"{}\";  Rating: {}; ReadCount: {}",
                         b.title, b.author, b.year, b.genre, b.rating, b.read_count);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std
