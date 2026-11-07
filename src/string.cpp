#include "string.hpp"
#include <string>
#include <istream>
#include <ostream>
#include <iostream>

String::String(const char* s) {
    head = list::from_string(s);
}

String::String(const String &s) {
    head = list::copy(s.head);
}

String::String(String&& s) {
    head = s.head;
    s.head = nullptr;
}

void String::swap(String &s) {
    list::Node* temp = head;
    head = s.head;
    s.head = temp;
}

String& String::operator=(const String &s) {
    if (this == &s) {
        return *this;
    }

    list::Node* new_head = list::copy(s.head);
    list::free(head);
    head = new_head;

    return *this;
}

String& String::operator=(String&& s) {
    if (this != &s) {
        list::free(head);
        head = s.head;
        s.head = nullptr;
    }

    return *this;
}

bool String::in_bounds(int index) const {
    return index >= 0 && index < list::length(head);
}

char String::operator[](int index) const {
    if (!in_bounds(index)) {
        std::cout << "Index out of bounds" << std::endl;
        return '\0';
    }

    return list::nth(head, index)->data;
}

int String::size() const {
    return list::length(head);
}

String String::reverse() const {
    return String(list::reverse(head));
}

int String::indexOf(const String& s) const {
    if (s.head == nullptr) {
        return 0;
    }

    list::Node* found = list::find_list(head, s.head);

    if (found == nullptr) {
        return -1;
    }

    return list::index(head, found);
}

int String::indexOf(const String& s) const {
    list::Node* found = list::find_list(head, s.head);

    if (found == nullptr) {
        return -1;
    }

    return list::index(head, found);

}

bool String::operator==(const String& s) const {
    return list::compare(head, s.head) == 0;
}

std::strong_ordering String::operator<=>(const String& s) const {
    return list::compare(head, s.head) <=> 0;
}

String String::operator+(const String& s) const {
    list::Node* result = list::append(head, s.head);
    return String(result);
}

String& String::operator+=(const String& s) {
    list::Node* added = list::copy(s.head);

    if (head == nullptr) {
        head = added;
    } else {
        list::Node* tail = list::last(head);
        tail->next = added;
    }

    return *this;
}

void String::print(std::ostream& out) const {
    list::print(out, head);
}

void String::read(std::istream& in) {
    std::string temp;

    if (in >> temp) {
        list::Node* new_head = list::from_string(temp.c_str());

        list::free(head);
        head = new_head;
    }
}

String::~String() {
    list::free(head);
}

String::String(list::Node* head) : head(head) {
}

std::ostream& operator<<(std::ostream& out, const String& s) {
    s.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, String& s) {
    s.read(in);
    return in;
}