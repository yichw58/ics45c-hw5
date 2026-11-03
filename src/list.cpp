#include "list.hpp"
#include <ostream>

namespace list {

Node* from_string(const char* s) {
    Node* head = nullptr;
    Node* tail = nullptr;

    while (*s != '\0'){
        Node* new_node = new Node{*s, nullptr};
        
        if (head == nullptr){
            head = new_node;
        }
        else{
            tail->next = new_node;
        }
        tail = new_node;
        ++s;
    }

    return head;
}

void free(Node* head) {
    while (head != nullptr) {
        Node* next_node = head->next;
        delete head;
        head = next_node;
    }
}

void print(std::ostream& out, Node* head){
    while (head != nullptr){
        out << head->data;
        head = head->next;
    }
}

Node* copy(Node* head) {
    Node* dup = nullptr;
    Node* tail = nullptr;

    while (head != nullptr) {
        Node* new_node = new Node{head->data, nullptr};
        
        if (dup == nullptr){
            dup = new_node;
        }
        else{
            tail->next = new_node;
        }
        tail = new_node;
        head = head->next;
    }
    return dup;
}


int compare(Node* lhs, Node* rhs) {
    while (lhs != nullptr && rhs != nullptr) {
        if (lhs->data != rhs->data) {
            return lhs->data - rhs->data;
        }

        lhs = lhs->next;
        rhs = rhs->next;
    }

    if (lhs == nullptr && rhs == nullptr) {
        return 0;
    }
    if (lhs == nullptr) {
        return -1;
    }
    return 1;
}

int compare(Node* lhs, Node* rhs, int n){
    int i = 0;
    for (; i < n && lhs != nullptr && rhs != nullptr;i++) {
        if (lhs->data != rhs->data) {
            return lhs->data - rhs->data;
        }

        lhs = lhs->next;
        rhs = rhs->next;
    }

    if (i == n){
        return 0;
    }
    if (lhs == nullptr && rhs == nullptr) {
        return 0;
    }
    if (lhs == nullptr) {
        return -1;
    }
    return 1;
}

int length(Node* head){
    int len = 0;
    while (head != nullptr){
        head = head->next;
        len++;
    }
    return len;
}

Node* reverse(Node* head) {
    Node* new_head = nullptr;

    while (head != nullptr) {
        Node* new_node = new Node{head->data, new_head};
        new_head = new_node;

        head = head->next;
    }

    return new_head;
}

Node* append(Node* lhs, Node* rhs){
    Node* result = copy(lhs);
    if (result == nullptr){
        return copy(rhs);
    }

    Node* p = result;
    
    while (p->next != nullptr){
        p = p->next;
    }

    Node* rhs_copy = copy(rhs);
    p->next = rhs_copy;

    return result;
}

int index(Node* head, Node* node) {
    int i = 0;

    while (head != node) {
        head = head->next;
        ++i;
    }

    return i;
}

Node* find_char(Node* head, char c) {
    while (head != nullptr) {
        if (head->data == c){
            return head;
        }
        head = head -> next;
    }

    return nullptr;
}


Node* find_list(Node* haystack, Node* needle) {
    if (needle == nullptr) {
        return haystack;
    }

    while (haystack != nullptr) {
        Node* p = haystack;
        Node* q = needle;

        while (p != nullptr && q != nullptr &&
               p->data == q->data) {
            p = p->next;
            q = q->next;
        }

        if (q == nullptr) {
            return haystack;
        }

        haystack = haystack->next;
    }

    return nullptr;
}

Node* nth(Node* head, int n){
    for (int i = 0; i < n; i++){
        head = head -> next;
              
    }
    return head;
}

Node* last(Node* head) {
    while (head->next != nullptr) {
        head = head->next;
    }

    return head;
}

}

