#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <utility>

#include "lab2/my_string.hpp"

// Вспомогательная функция: содержимое String -> std::string
static std::string str(const String& s) {
    std::ostringstream os;
    s.print(os);
    return os.str();
}

TEST(Base, DefaultConstr) {
    String s;
    EXPECT_EQ(s.size(), 0);
    EXPECT_EQ(s.capacity(), 1);
    EXPECT_EQ(str(s), "");
}

TEST(Base, ConstrFromString) {
    String s("Hello");
    EXPECT_EQ(s.size(), 5);
    EXPECT_EQ(str(s), "Hello");

    String empty("");
    EXPECT_EQ(empty.size(), 0);
    EXPECT_EQ(str(empty), "");
}

TEST(RuleOfFive, CopyConstructor) {
    String a("Hello");
    String b(a);
    EXPECT_EQ(str(b), "Hello");

    b.append(" world");          // изменяем копию
    EXPECT_EQ(str(a), "Hello");  // оригинал не затронут
    EXPECT_EQ(str(b), "Hello world");
}

TEST(RuleOfFive, MoveConstructor) {
    String a("Hello");
    String b(std::move(a));
    EXPECT_EQ(str(b), "Hello");
    EXPECT_EQ(b.size(), 5);
    EXPECT_EQ(a.size(), 0);  // источник обнулен
}

TEST(RuleOfFive, CopyAssignment) {
    String a("abc");
    String b("something longer");
    b = a;
    EXPECT_EQ(str(b), "abc");

    b.append("d");
    EXPECT_EQ(str(a), "abc");  // независимые объекты
}

TEST(RuleOfFive, SelfAssignment) {
    String a("Hello");
    a = a;
    EXPECT_EQ(str(a), "Hello");
    EXPECT_EQ(a.size(), 5);
}

TEST(RuleOfFive, MoveAssignment) {
    String a("old");
    a = String("brand new value");  // временный объект -> перемещение
    EXPECT_EQ(str(a), "brand new value");

    String b("x");
    a = std::move(b);
    EXPECT_EQ(str(a), "x");
}

TEST(RuleOfFive, Swaps) {
    String a("first");
    String b("second one");
    a.swap(b);
    EXPECT_EQ(str(a), "second one");
    EXPECT_EQ(str(b), "first");
    EXPECT_EQ(a.size(), 10u);
    EXPECT_EQ(b.size(), 5u);
}

TEST(Append, Capacity) {
    String s("abcd");  // size 4, capacity 4
    EXPECT_EQ(s.capacity(), 4);
    s.append("e");  // не влезает -> удвоение
    EXPECT_EQ(s.capacity(), 8);
    EXPECT_EQ(str(s), "abcde");

    s.append("fgh");  // 8 символов, влезает без реаллокации
    EXPECT_EQ(s.capacity(), 8);
    EXPECT_EQ(str(s), "abcdefgh");

    s.append("ijklmnopqrstu");  // не хватает даже удвоения -> ровно нужное
    EXPECT_EQ(str(s), "abcdefghijklmnopqrstu");
    EXPECT_EQ(s.size(), 21);
}

TEST(Append, Append) {
    String s;
    s.append("");
    EXPECT_EQ(str(s), "");

    s.append("abc");
    s.append("");
    EXPECT_EQ(str(s), "abc");
    EXPECT_EQ(s.size(), 3u);
}

TEST(Fing, Substring) {
    String s("Hello, World!");
    EXPECT_EQ(s.find("World"), 7);
    EXPECT_EQ(s.find("Hello"), 0);  // в начале
    EXPECT_EQ(s.find("!"), 12);     // в самом конце
}

TEST(Fing, NotFound) {
    String s("abc");
    EXPECT_EQ(s.find("x"), String::npos);
    EXPECT_EQ(s.find("abcd"), String::npos);  // искомая длиннее строки
    EXPECT_EQ(s.find("abc"), 0);              // совпадает целиком
    EXPECT_EQ(s.find(""), 0);                 // пустая подстрока

    String empty;
    EXPECT_EQ(empty.find("a"), String::npos);
}

TEST(Wrap, WrapsByWords) {
    String s("aa bb ccc");
    EXPECT_EQ(str(s.wrap(5)), "aa bb\nccc");
    EXPECT_EQ(str(s.wrap(4)), "aa\nbb\nccc");
    EXPECT_EQ(str(s.wrap(100)), "aa bb ccc");  // всё влезает
    EXPECT_EQ(str(s), "aa bb ccc");            // оригинал не изменился
}

TEST(Wrap, LongWordStaysWhole) {
    String s("a verylongword b");
    EXPECT_EQ(str(s.wrap(4)), "a\nverylongword\nb");
}

TEST(Wrap, EmptyAndExtraSpaces) {
    EXPECT_EQ(str(String().wrap(5)), "");
    EXPECT_EQ(str(String("   ").wrap(5)), "");
    EXPECT_EQ(str(String("  ab   cd  ").wrap(5)), "ab cd");
}