#include <algorithm>
#include <gtest/gtest.h>
#include <iterator>
#include <tuple>
#include <type_traits>

#include "book.hpp"
#include "book_database.hpp"
#include "filters.hpp"
#include "statsistics.hpp"

TEST(BookDatabase, Empty) {
    bookdb::BookDatabase db;
    ASSERT_TRUE(db.empty());
    ASSERT_EQ(db.size(), 0);
    ASSERT_EQ(db.begin(), db.end());

    ASSERT_TRUE(db.GetBooks().empty());
    ASSERT_TRUE(db.GetAuthors().empty());
}

TEST(BookDatabase, CreateByConstructor) {
    bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.5, 120},
                            {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Fiction, 4.8, 156}};

    ASSERT_TRUE(!db.empty());
    ASSERT_EQ(db.size(), 3);

    ASSERT_EQ(db.begin()->title, "Animal Farm");
    ASSERT_EQ(db.begin()->author, "George Orwell");
    ASSERT_EQ(db.begin()->year, 1945);
    ASSERT_EQ(db.begin()->genre, bookdb::Genre::Fiction);
    ASSERT_DOUBLE_EQ(db.begin()->rating, 4.4);
    ASSERT_EQ(db.begin()->read_count, 143);

    ASSERT_EQ(std::prev(db.end())->title, "To Kill a Mockingbird");
    ASSERT_EQ(std::prev(db.end())->author, "Harper Lee");
    ASSERT_EQ(std::prev(db.end())->year, 1960);
    ASSERT_EQ(std::prev(db.end())->genre, bookdb::Genre::Fiction);
    ASSERT_DOUBLE_EQ(std::prev(db.end())->rating, 4.8);
    ASSERT_EQ(std::prev(db.end())->read_count, 156);
}

TEST(BookDatabase, PushBack) {
    bookdb::BookDatabase db;
    ASSERT_EQ(db.size(), 0);
    db.PushBack(bookdb::Book("Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143));
    ASSERT_EQ(db.size(), 1);
    db.PushBack(bookdb::Book("To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Fiction, 4.8, 156));
    ASSERT_EQ(db.size(), 2);
    ASSERT_TRUE(!db.empty());

    ASSERT_EQ(db.begin()->title, "Animal Farm");
    ASSERT_EQ(db.begin()->author, "George Orwell");
    ASSERT_EQ(db.begin()->year, 1945);
    ASSERT_EQ(db.begin()->genre, bookdb::Genre::Fiction);
    ASSERT_DOUBLE_EQ(db.begin()->rating, 4.4);
    ASSERT_EQ(db.begin()->read_count, 143);

    ASSERT_EQ(std::prev(db.end())->title, "To Kill a Mockingbird");
    ASSERT_EQ(std::prev(db.end())->author, "Harper Lee");
    ASSERT_EQ(std::prev(db.end())->year, 1960);
    ASSERT_EQ(std::prev(db.end())->genre, bookdb::Genre::Fiction);
    ASSERT_DOUBLE_EQ(std::prev(db.end())->rating, 4.8);
    ASSERT_EQ(std::prev(db.end())->read_count, 156);
}

TEST(BookDatabase, EmplaceBack) {
    bookdb::BookDatabase db;
    ASSERT_EQ(db.size(), 0);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143);
    ASSERT_EQ(db.size(), 1);
    db.EmplaceBack("To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Fiction, 4.8, 156);
    ASSERT_EQ(db.size(), 2);
    ASSERT_TRUE(!db.empty());

    ASSERT_EQ(db.begin()->title, "Animal Farm");
    ASSERT_EQ(db.begin()->author, "George Orwell");
    ASSERT_EQ(db.begin()->year, 1945);
    ASSERT_EQ(db.begin()->genre, bookdb::Genre::Fiction);
    ASSERT_DOUBLE_EQ(db.begin()->rating, 4.4);
    ASSERT_EQ(db.begin()->read_count, 143);

    ASSERT_EQ(std::prev(db.end())->title, "To Kill a Mockingbird");
    ASSERT_EQ(std::prev(db.end())->author, "Harper Lee");
    ASSERT_EQ(std::prev(db.end())->year, 1960);
    ASSERT_EQ(std::prev(db.end())->genre, bookdb::Genre::Fiction);
    ASSERT_DOUBLE_EQ(std::prev(db.end())->rating, 4.8);
    ASSERT_EQ(std::prev(db.end())->read_count, 156);
}

TEST(BookDatabase, GetBooksAuthors) {
    bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.5, 120},
                            {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Fiction, 4.8, 156}};

    ASSERT_TRUE(!db.GetBooks().empty());
    ASSERT_TRUE(!db.GetAuthors().empty());
    ASSERT_EQ(db.GetBooks().size(), 3);
    ASSERT_EQ(db.GetAuthors().size(), 3);

    ASSERT_NE(db.GetAuthors().find("George Orwell"), db.GetAuthors().end());
    ASSERT_NE(db.GetAuthors().find("F. Scott Fitzgerald"), db.GetAuthors().end());
    ASSERT_NE(db.GetAuthors().find("Harper Lee"), db.GetAuthors().end());

    ASSERT_EQ(db.GetAuthors().find("Lee Harper"), db.GetAuthors().end());
}

TEST(BookDatabase, SomeBooksOneAuthor) {
    bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Fiction, 4.3, 142},
                            {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Fiction, 4.2, 141}};

    ASSERT_FALSE(db.GetBooks().empty());
    ASSERT_FALSE(db.GetAuthors().empty());
    ASSERT_EQ(db.GetBooks().size(), 3);
    ASSERT_EQ(db.GetAuthors().size(), 1);

    ASSERT_NE(db.GetAuthors().find("George Orwell"), db.GetAuthors().end());
}

TEST(BookDatabase, Iterator) {
    bookdb::Book book1("Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143);
    bookdb::Book book2("The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.5, 120);
    bookdb::Book book3("To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Fiction, 4.8, 156);
    bookdb::BookDatabase db{book1, book2, book3};

    auto it = db.begin();
    ASSERT_EQ(book1, *it);

    ++it;
    ASSERT_EQ(book2, *it);

    ++it;
    ASSERT_EQ(book3, *it);

    ++it;
    ASSERT_EQ(it, db.end());

    --it;
    ASSERT_EQ(book3, *it);
}

template <typename T>
concept HasTypes = requires {
    typename T::value_type;
    typename T::size_type;
    typename T::difference_type;
    typename T::reference;
    typename T::const_reference;
    typename T::pointer;
    typename T::const_pointer;
    typename T::iterator;
    typename T::const_iterator;
    typename T::reverse_iterator;
    typename T::const_reverse_iterator;
};

TEST(BookDatabase, Aliases) {
    bookdb::BookDatabase db;
    ASSERT_TRUE(HasTypes<decltype(db)>);
}

TEST(Statistics, Histogram) {
    {
        bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                                {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Fiction, 4.3, 142},
                                {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Fiction, 4.2, 141}};

        auto result = bookdb::buildAuthorHistogramFlat(db);
        ASSERT_EQ(result.size(), 1);
        ASSERT_EQ(result.begin()->first, "George Orwell");
        ASSERT_EQ(result.begin()->second, 3);
    }
    {
        bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                                {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.5, 120},
                                {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Fiction, 4.8, 156},
                                {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Fiction, 4.3, 142},
                                {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Fiction, 4.2, 141},
                                {"To Kill a Mockingbird2", "Harper Lee", 1961, bookdb::Genre::Fiction, 4.8, 16}};

        auto result = bookdb::buildAuthorHistogramFlat(db);
        ASSERT_EQ(result.size(), 3);
        ASSERT_EQ(result.begin()->first, "F. Scott Fitzgerald");
        ASSERT_EQ(result.begin()->second, 1);
        ASSERT_EQ(std::next(result.begin())->first, "George Orwell");
        ASSERT_EQ(std::next(result.begin())->second, 3);
        ASSERT_EQ(std::next(result.begin(), 2)->first, "Harper Lee");
        ASSERT_EQ(std::next(result.begin(), 2)->second, 2);
    }
}

TEST(Statistics, GenreRatings) {
    {
        bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                                {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Fiction, 4.3, 142},
                                {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Fiction, 4.2, 141}};

        auto result = bookdb::calculateGenreRatings(db.begin(), db.end());
        ASSERT_EQ(result.size(), 1);
        ASSERT_EQ(result.begin()->first, bookdb::Genre::Fiction);
        ASSERT_EQ(result.begin()->second, 4.3);
    }
    {
        bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                                {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.6, 120},
                                {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Mystery, 4.8, 156},
                                {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Mystery, 4.5, 142},
                                {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Mystery, 4.2, 141},
                                {"To Kill a Mockingbird2", "Harper Lee", 1961, bookdb::Genre::Unknown, 4.8, 16}};

        auto result = bookdb::calculateGenreRatings(db.begin(), db.end());
        ASSERT_EQ(result.size(), 3);
        ASSERT_EQ(result.begin()->first, bookdb::Genre::Fiction);
        ASSERT_EQ(result.begin()->second, 4.5);
        ASSERT_EQ(std::next(result.begin())->first, bookdb::Genre::Mystery);
        ASSERT_EQ(std::next(result.begin())->second, 4.5);
        ASSERT_EQ(std::next(result.begin(), 2)->first, bookdb::Genre::Unknown);
        ASSERT_EQ(std::next(result.begin(), 2)->second, 4.8);
    }
}

TEST(Statistics, RandomBooks) {
    {
        bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                                {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.6, 120},
                                {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Mystery, 4.8, 156},
                                {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Mystery, 4.5, 142},
                                {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Mystery, 4.2, 141},
                                {"To Kill a Mockingbird2", "Harper Lee", 1961, bookdb::Genre::Unknown, 4.8, 16}};

        auto result = bookdb::sampleRandomBooks(db, 3);
        ASSERT_EQ(result.size(), 3);
        auto pos1 = std::distance(db.begin(), std::find(db.begin(), db.end(), result.front()));
        auto pos2 = std::distance(db.begin(), std::find(db.begin(), db.end(), *std::next(result.begin())));
        auto pos3 = std::distance(db.begin(), std::find(db.begin(), db.end(), result.back()));
    }
    {
        bookdb::BookDatabase db;
        auto result = bookdb::sampleRandomBooks(db, 3);
        ASSERT_TRUE(result.empty());
    }
}

TEST(Statistics, TopNBy) {
    bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.6, 120},
                            {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Mystery, 4.8, 156},
                            {"Animal Farm1", "George Orwell", 1946, bookdb::Genre::Mystery, 4.5, 142},
                            {"Animal Farm2", "George Orwell", 1947, bookdb::Genre::Mystery, 4.2, 141},
                            {"To Kill a Mockingbird2", "Harper Lee", 1961, bookdb::Genre::Unknown, 4.9, 16}};
    {
        auto result = bookdb::getTopNBy(db, 3, bookdb::comp::LessByRating{});
        ASSERT_EQ(result.size(), 3);
        ASSERT_EQ(result.front().get().title, "To Kill a Mockingbird2");
        ASSERT_EQ(std::next(result.begin())->get().title, "To Kill a Mockingbird");
        ASSERT_EQ(result.back().get().title, "The Great Gatsby");
    }
    {
        auto result = bookdb::getTopNBy(db, 2, bookdb::comp::LessByReadCount{});
        ASSERT_EQ(result.size(), 2);
        ASSERT_EQ(result.front().get().read_count, 16);
        ASSERT_EQ(result.back().get().read_count, 120);
    }
    {
        bookdb::BookDatabase db;
        auto result = bookdb::getTopNBy(db, 3, bookdb::comp::LessByRating{});
        ASSERT_TRUE(result.empty());
    }
}

TEST(Statistics, AverageRating) {
    {
        bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                                {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.5, 120},
                                {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Mystery, 4.8, 156},
                                {"Pride and Prejudice", "Jane Austen", 1813, bookdb::Genre::Fiction, 4.6, 178},
                                {"The Catcher in the Rye", "J.D. Salinger", 1951, bookdb::Genre::Fiction, 4.3, 112},
                                {"Brave New World", "Aldous Huxley", 1932, bookdb::Genre::Mystery, 4.5, 98},
                                {"Jane Eyre", "Charlotte Brontë", 1847, bookdb::Genre::Fiction, 4.3, 110},
                                {"The Hobbit", "J.R.R. Tolkien", 1937, bookdb::Genre::Fiction, 4.9, 203},
                                {"Lord of the Flies", "William Golding", 1954, bookdb::Genre::Biography, 4.2, 89}};

        auto avr_rating = calculateAverageRating(db);
        ASSERT_DOUBLE_EQ(avr_rating.value(), 4.5);
    }
    {
        bookdb::BookDatabase db;
        auto avr_rating = calculateAverageRating(db);
        ASSERT_EQ(avr_rating.error(), "empty dadabase");
    }
}

TEST(Filters, filterBooks) {
    auto get_count_genre = [](const auto &result, bookdb::Genre genre) {
        return std::count_if(result.begin(), result.end(),
                             [genre](const auto &book) { return book.get().genre == genre; });
    };

    bookdb::BookDatabase db{{"Animal Farm", "George Orwell", 1945, bookdb::Genre::Fiction, 4.4, 143},
                            {"The Great Gatsby", "F. Scott Fitzgerald", 1925, bookdb::Genre::Fiction, 4.5, 120},
                            {"To Kill a Mockingbird", "Harper Lee", 1960, bookdb::Genre::Mystery, 4.8, 156},
                            {"Pride and Prejudice", "Jane Austen", 1813, bookdb::Genre::Fiction, 4.7, 178},
                            {"The Catcher in the Rye", "J.D. Salinger", 1951, bookdb::Genre::Fiction, 4.3, 112},
                            {"Brave New World", "Aldous Huxley", 1932, bookdb::Genre::Mystery, 4.5, 98},
                            {"Jane Eyre", "Charlotte Brontë", 1847, bookdb::Genre::Fiction, 4.6, 110},
                            {"The Hobbit", "J.R.R. Tolkien", 1937, bookdb::Genre::Fiction, 4.9, 203},
                            {"Lord of the Flies", "William Golding", 1954, bookdb::Genre::Biography, 4.2, 89}};
    {
        auto result =
            bookdb::filterBooks(db.begin(), db.end(),
                                bookdb::any_of(bookdb::GenreIs(bookdb::Genre::Mystery),
                                               bookdb::GenreIs(bookdb::Genre::Biography), bookdb::RatingAbove(4.8)));
        ASSERT_EQ(result.size(), 4);
        ASSERT_EQ(get_count_genre(result, bookdb::Genre::Mystery), 2);
        ASSERT_EQ(get_count_genre(result, bookdb::Genre::Biography), 1);
        auto it = std::find_if(result.begin(), result.end(),
                               [](const auto &book) { return book.get().title == "The Hobbit"; });
        ASSERT_TRUE(it != result.end());
    }
    {
        auto result =
            filterBooks(db.begin(), db.end(), all_of(bookdb::YearBetween(1900, 1999), bookdb::RatingAbove(4.5)));
        ASSERT_EQ(result.size(), 4);
        ASSERT_EQ(result.front().get().title, "The Great Gatsby");
        ASSERT_EQ(std::next(result.begin())->get().title, "To Kill a Mockingbird");
        ASSERT_EQ(std::next(result.begin(), 2)->get().title, "Brave New World");
        ASSERT_EQ(result.back().get().title, "The Hobbit");
    }
    {
        bookdb::BookDatabase db;
        auto result =
            filterBooks(db.begin(), db.end(), all_of(bookdb::YearBetween(1900, 1999), bookdb::RatingAbove(4.5)));
        ASSERT_TRUE(result.empty());
    }
}
