#include <gtest/gtest.h>
#include <sstream>
#include "list.hpp"
#include <string>

using namespace std;
using list::Node;

TEST(ListTests, FromStringBasic) {
    Node* const foo_list_head = list::from_string("foo");
    Node* foo_list = foo_list_head;

    EXPECT_EQ(foo_list->data, 'f');
    // ASSERT instead of EXPECT means: end the test here if this fails, do not try to continue
    // running. This is useful to prevent early crashes.
    ASSERT_NE(foo_list->next, nullptr);

    foo_list = foo_list->next;
    EXPECT_EQ(foo_list->data, 'o');
    ASSERT_NE(foo_list->next, nullptr);

    foo_list = foo_list->next;
    EXPECT_EQ(foo_list->data, 'o');
    ASSERT_EQ(foo_list->next, nullptr);

    list::free(foo_list_head);
}

TEST(ListTests, Length) {
    Node* const head = list::from_string("foo");
    EXPECT_EQ(list::length(head), 3);
    list::free(head);
}

// Add remaining tests below. All tests should follow
// the format of `TEST(ListTests, <TestName>){}`.

TEST(ListTests, Print) {
    Node* head = list::from_string("CAT");
    std::ostringstream out;

    list::print(out, head);

    EXPECT_EQ(out.str(), "CAT");

    list::free(head);
}



TEST(ListTests, FromStringEmpty) {
    EXPECT_EQ(list::from_string(""), nullptr);
}

TEST(ListTests, FromStringSingle) {
    Node* head = list::from_string("A");
    ASSERT_NE(head, nullptr);
    EXPECT_EQ(head->data, 'A');
    EXPECT_EQ(head->next, nullptr);
    list::free(head);
}

TEST(ListTests, FreeEmpty) {
    list::free(nullptr);
    SUCCEED();
}

TEST(ListTests, PrintEmpty) {
    std::ostringstream out;
    list::print(out, nullptr);
    EXPECT_EQ(out.str(), "");
}

TEST(ListTests, Copy) {
    Node* original = list::from_string("ABC");
    Node* duplicate = list::copy(original);

    ASSERT_NE(duplicate, nullptr);
    EXPECT_EQ(list::length(duplicate), 3);

    Node* p = original;
    Node* q = duplicate;

    while (p != nullptr && q != nullptr) {
        EXPECT_EQ(p->data, q->data);
        EXPECT_NE(p, q);
        p = p->next;
        q = q->next;
    }

    EXPECT_EQ(p, nullptr);
    EXPECT_EQ(q, nullptr);

    list::free(original);
    list::free(duplicate);
}

TEST(ListTests, CopyEmpty) {
    EXPECT_EQ(list::copy(nullptr), nullptr);
}

TEST(ListTests, Compare) {
    Node* a = list::from_string("ABC");
    Node* b = list::from_string("ABD");
    Node* c = list::from_string("AB");
    Node* d = list::from_string("ABC");

    EXPECT_EQ(list::compare(a, d), 0);
    EXPECT_LT(list::compare(a, b), 0);
    EXPECT_GT(list::compare(b, a), 0);
    EXPECT_GT(list::compare(a, c), 0);
    EXPECT_LT(list::compare(c, a), 0);
    EXPECT_EQ(list::compare(nullptr, nullptr), 0);

    list::free(a);
    list::free(b);
    list::free(c);
    list::free(d);
}

TEST(ListTests, CompareN) {
    Node* a = list::from_string("APPLE");
    Node* b = list::from_string("APRICOT");

    EXPECT_EQ(list::compare(a, b, 0), 0);
    EXPECT_EQ(list::compare(a, b, 1), 0);
    EXPECT_EQ(list::compare(a, b, 2), 0);
    EXPECT_LT(list::compare(a, b, 3), 0);
    EXPECT_EQ(list::compare(nullptr, nullptr, 5), 0);

    list::free(a);
    list::free(b);
}

TEST(ListTests, LengthEdges) {
    EXPECT_EQ(list::length(nullptr), 0);

    Node* one = list::from_string("A");
    Node* two = list::from_string("AB");

    EXPECT_EQ(list::length(one), 1);
    EXPECT_EQ(list::length(two), 2);

    list::free(one);
    list::free(two);
}

TEST(ListTests, Reverse) {
    Node* original = list::from_string("ABC");
    Node* reversed = list::reverse(original);

    ASSERT_NE(reversed, nullptr);
    EXPECT_EQ(reversed->data, 'C');
    ASSERT_NE(reversed->next, nullptr);
    EXPECT_EQ(reversed->next->data, 'B');
    ASSERT_NE(reversed->next->next, nullptr);
    EXPECT_EQ(reversed->next->next->data, 'A');
    EXPECT_EQ(reversed->next->next->next, nullptr);

    EXPECT_NE(original, reversed);
    EXPECT_EQ(original->data, 'A');

    list::free(original);
    list::free(reversed);
}

TEST(ListTests, ReverseEmpty) {
    EXPECT_EQ(list::reverse(nullptr), nullptr);
}

TEST(ListTests, Append) {
    Node* lhs = list::from_string("AB");
    Node* rhs = list::from_string("CD");
    Node* result = list::append(lhs, rhs);

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(list::length(result), 4);

    EXPECT_EQ(result->data, 'A');
    EXPECT_EQ(result->next->data, 'B');
    EXPECT_EQ(result->next->next->data, 'C');
    EXPECT_EQ(result->next->next->next->data, 'D');

    EXPECT_NE(result, lhs);
    EXPECT_NE(result->next->next, rhs);

    list::free(lhs);
    list::free(rhs);
    list::free(result);
}

TEST(ListTests, AppendEmpty) {
    Node* a = list::from_string("ABC");

    Node* left_empty = list::append(nullptr, a);
    Node* right_empty = list::append(a, nullptr);

    EXPECT_EQ(list::length(left_empty), 3);
    EXPECT_EQ(list::length(right_empty), 3);

    EXPECT_NE(left_empty, a);
    EXPECT_NE(right_empty, a);

    EXPECT_EQ(list::append(nullptr, nullptr), nullptr);

    list::free(a);
    list::free(left_empty);
    list::free(right_empty);
}

TEST(ListTests, Index) {
    Node* head = list::from_string("ABA");

    EXPECT_EQ(list::index(head, head), 0);
    EXPECT_EQ(list::index(head, head->next), 1);
    EXPECT_EQ(list::index(head, head->next->next), 2);

    list::free(head);
}

TEST(ListTests, FindChar) {
    Node* head = list::from_string("BANANA");

    EXPECT_EQ(list::find_char(head, 'B'), head);
    EXPECT_EQ(list::find_char(head, 'A'), head->next);
    EXPECT_EQ(list::find_char(head, 'Z'), nullptr);
    EXPECT_EQ(list::find_char(head, '\0'), nullptr);
    EXPECT_EQ(list::find_char(nullptr, 'A'), nullptr);

    list::free(head);
}

TEST(ListTests, FindList) {
    Node* haystack = list::from_string("BANANA");
    Node* needle = list::from_string("ANA");
    Node* missing = list::from_string("XYZ");

    EXPECT_EQ(list::find_list(haystack, needle), haystack->next);
    EXPECT_EQ(list::find_list(haystack, missing), nullptr);
    EXPECT_EQ(list::find_list(haystack, nullptr), haystack);
    EXPECT_EQ(list::find_list(nullptr, nullptr), nullptr);
    EXPECT_EQ(list::find_list(nullptr, needle), nullptr);

    list::free(haystack);
    list::free(needle);
    list::free(missing);
}

TEST(ListTests, FindListPartialMatch) {
    Node* haystack = list::from_string("ABABC");
    Node* needle = list::from_string("ABC");

    EXPECT_EQ(list::find_list(haystack, needle),
              haystack->next->next);

    list::free(haystack);
    list::free(needle);
}

TEST(ListTests, Nth) {
    Node* head = list::from_string("ABC");

    EXPECT_EQ(list::nth(head, 0), head);
    EXPECT_EQ(list::nth(head, 1), head->next);
    EXPECT_EQ(list::nth(head, 2), head->next->next);

    list::free(head);
}

TEST(ListTests, Last) {
    Node* head = list::from_string("ABC");

    EXPECT_EQ(list::last(head), head->next->next);

    list::free(head);
}

TEST(ListTests, LastSingle) {
    Node* head = list::from_string("A");

    EXPECT_EQ(list::last(head), head);

    list::free(head);
}


TEST(ListTests, CompareNullEdges) {
    Node* a = list::from_string("A");

    EXPECT_LT(list::compare(nullptr, a), 0);
    EXPECT_GT(list::compare(a, nullptr), 0);
    EXPECT_EQ(list::compare(nullptr, nullptr), 0);

    list::free(a);
}

TEST(ListTests, CompareNBoundaries) {
    Node* a = list::from_string("AB");
    Node* b = list::from_string("ABC");
    Node* c = list::from_string("AX");

    EXPECT_EQ(list::compare(a, b, 0), 0);
    EXPECT_EQ(list::compare(a, b, 1), 0);
    EXPECT_EQ(list::compare(a, b, 2), 0);
    EXPECT_LT(list::compare(a, b, 3), 0);
    EXPECT_GT(list::compare(b, a, 10), 0);
    EXPECT_LT(list::compare(a, c, 2), 0);

    EXPECT_LT(list::compare(nullptr, a, 1), 0);
    EXPECT_EQ(list::compare(nullptr, a, 0), 0);

    list::free(a);
    list::free(b);
    list::free(c);
}

TEST(ListTests, CopyIndependence) {
    Node* original = list::from_string("ABC");
    Node* duplicate = list::copy(original);

    ASSERT_NE(duplicate, nullptr);

    duplicate->data = 'Z';

    EXPECT_EQ(original->data, 'A');
    EXPECT_EQ(duplicate->data, 'Z');
    EXPECT_EQ(list::length(original), 3);
    EXPECT_EQ(list::length(duplicate), 3);

    list::free(original);
    list::free(duplicate);
}

TEST(ListTests, ReverseDeepCopy) {
    Node* original = list::from_string("ABCD");
    Node* reversed = list::reverse(original);

    ASSERT_NE(reversed, nullptr);

    EXPECT_EQ(list::length(reversed), 4);

    for (Node* p = reversed; p != nullptr; p = p->next) {
        for (Node* q = original; q != nullptr; q = q->next) {
            EXPECT_NE(p, q);
        }
    }

    EXPECT_EQ(original->data, 'A');
    EXPECT_EQ(reversed->data, 'D');

    list::free(original);
    list::free(reversed);
}

TEST(ListTests, AppendDeepCopy) {
    Node* a = list::from_string("AB");
    Node* b = list::from_string("CD");
    Node* result = list::append(a, b);

    ASSERT_NE(result, nullptr);

    EXPECT_EQ(list::length(result), 4);

    for (Node* p = result; p != nullptr; p = p->next) {
        for (Node* q = a; q != nullptr; q = q->next) {
            EXPECT_NE(p, q);
        }
        for (Node* q = b; q != nullptr; q = q->next) {
            EXPECT_NE(p, q);
        }
    }

    EXPECT_EQ(a->data, 'A');
    EXPECT_EQ(b->data, 'C');

    list::free(a);
    list::free(b);
    list::free(result);
}

TEST(ListTests, FindCharLast) {
    Node* head = list::from_string("ABCA");

    EXPECT_EQ(list::find_char(head, 'C'), head->next->next);
    EXPECT_EQ(list::find_char(head, 'A'), head);

    Node* single = list::from_string("Z");
    EXPECT_EQ(list::find_char(single, 'Z'), single);
    EXPECT_EQ(list::find_char(single, 'A'), nullptr);

    list::free(head);
    list::free(single);
}

TEST(ListTests, FindListOverlap) {
    Node* haystack = list::from_string("AAAAB");
    Node* needle = list::from_string("AAB");

    EXPECT_EQ(list::find_list(haystack, needle),
              haystack->next->next);

    Node* same = list::from_string("AAAAB");
    EXPECT_EQ(list::find_list(haystack, same), haystack);

    list::free(haystack);
    list::free(needle);
    list::free(same);
}

TEST(ListTests, LongList5000) {
    std::string text(5000, 'A');

    Node* head = list::from_string(text.c_str());
    ASSERT_NE(head, nullptr);

    EXPECT_EQ(list::length(head), 5000);

    Node* copied = list::copy(head);
    EXPECT_EQ(list::length(copied), 5000);
    EXPECT_EQ(list::compare(head, copied), 0);

    Node* reversed = list::reverse(head);
    EXPECT_EQ(list::length(reversed), 5000);

    list::free(head);
    list::free(copied);
    list::free(reversed);
}

TEST(ListTests, FindListSingleAndEnd) {
    Node* haystack = list::from_string("ABCDE");
    Node* needle = list::from_string("DE");
    Node* single = list::from_string("E");
    Node* tooLong = list::from_string("ABCDEF");

    EXPECT_EQ(list::find_list(haystack, needle),
              haystack->next->next->next);

    EXPECT_EQ(list::find_list(haystack, single),
              list::last(haystack));

    EXPECT_EQ(list::find_list(haystack, tooLong), nullptr);

    list::free(haystack);
    list::free(needle);
    list::free(single);
    list::free(tooLong);
}

TEST(ListTests, ReverseSingleNode) {
    Node* original = list::from_string("A");
    Node* reversed = list::reverse(original);

    ASSERT_NE(reversed, nullptr);
    EXPECT_NE(reversed, original);
    EXPECT_EQ(reversed->data, 'A');
    EXPECT_EQ(reversed->next, nullptr);

    list::free(original);
    list::free(reversed);
}

TEST(ListTests, CompareNExactLength) {
    Node* a = list::from_string("AB");
    Node* b = list::from_string("ABC");

    EXPECT_EQ(list::compare(a, b, 2), 0);
    EXPECT_LT(list::compare(a, b, 3), 0);
    EXPECT_GT(list::compare(b, a, 3), 0);

    list::free(a);
    list::free(b);
}


TEST(ListTests, NthBoundary) {
    Node* head = list::from_string("AB");

    EXPECT_EQ(list::nth(head, 0), head);
    EXPECT_EQ(list::nth(head, 1), head->next);
    EXPECT_EQ(list::nth(head, 2), nullptr);

    Node* one = list::from_string("Z");
    EXPECT_EQ(list::nth(one, 0), one);
    EXPECT_EQ(list::nth(one, 1), nullptr);

    list::free(head);
    list::free(one);
}

TEST(ListTests, CompareNFirstDifference) {
    Node* a = list::from_string("ABCDE");
    Node* b = list::from_string("ABCDZ");

    EXPECT_EQ(list::compare(a, b, 4), 0);
    EXPECT_LT(list::compare(a, b, 5), 0);
    EXPECT_LT(list::compare(a, b, 10), 0);
    EXPECT_GT(list::compare(b, a, 5), 0);

    list::free(a);
    list::free(b);
}

TEST(ListTests, FindListRepeatedPrefix) {
    Node* h = list::from_string("AAAAAAB");
    Node* n = list::from_string("AAAB");

    EXPECT_EQ(list::find_list(h, n),
              list::nth(h, 3));

    Node* missing = list::from_string("AAAC");
    EXPECT_EQ(list::find_list(h, missing), nullptr);

    list::free(h);
    list::free(n);
    list::free(missing);
}

TEST(ListTests, AppendSameInput) {
    Node* original = list::from_string("ABC");
    Node* result = list::append(original, original);

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(list::length(result), 6);

    Node* expected = list::from_string("ABCABC");
    EXPECT_EQ(list::compare(result, expected), 0);

    for (Node* p = result; p != nullptr; p = p->next) {
        for (Node* q = original; q != nullptr; q = q->next) {
            EXPECT_NE(p, q);
        }
    }

    EXPECT_EQ(list::length(original), 3);

    list::free(original);
    list::free(result);
    list::free(expected);
}

TEST(ListTests, LongListDifferentCharacters) {
    std::string text(5000, 'A');
    text[0] = 'B';
    text[2499] = 'C';
    text[4999] = 'D';

    Node* head = list::from_string(text.c_str());
    ASSERT_NE(head, nullptr);

    EXPECT_EQ(list::length(head), 5000);
    EXPECT_EQ(list::nth(head, 0)->data, 'B');
    EXPECT_EQ(list::nth(head, 2499)->data, 'C');
    EXPECT_EQ(list::nth(head, 4999)->data, 'D');
    EXPECT_EQ(list::last(head)->data, 'D');

    Node* reversed = list::reverse(head);
    ASSERT_NE(reversed, nullptr);

    EXPECT_EQ(list::nth(reversed, 0)->data, 'D');
    EXPECT_EQ(list::nth(reversed, 2500)->data, 'C');
    EXPECT_EQ(list::last(reversed)->data, 'B');

    list::free(head);
    list::free(reversed);
}

TEST(ListTests, PrintLongAndPunctuation) {
    std::string text = "Hello, World! 123 @#$";
    Node* head = list::from_string(text.c_str());

    std::ostringstream out;
    list::print(out, head);

    EXPECT_EQ(out.str(), text);

    list::free(head);
}
