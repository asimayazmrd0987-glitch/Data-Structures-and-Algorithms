// Give the independent classroom demos different entry-point names for testing.
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>
#define main listDemo
#include "DSA in C++/Linked List/Singly Linked List/Insert_at_desired_position.cpp"
#undef main
#define main countDemo
#include "DSA in C++/Searching & Sorting/Counting_sort.cpp"
#undef main
#define main radixDemo
#include "DSA in C++/Searching & Sorting/Radix_sort.cpp"
#undef main
#include "DSA in C++/Tricky(difícil)/matrix.h"

#define main postfixDemo
#include "DSA in C++/Stack/postfix_algorithm.cpp"
#undef main

#define main mergeDemo
#include "DSA in C++/Searching & Sorting/merge_sort.cpp"
#undef main

int main() {
    assert(evaluatePostfix("10 3 -") == 7);
    for (auto bad : {"", "5 +", "4 0 /", "2 3", "4bad", "2147483647 1 +"}) {
        bool rejected = false;
        try { evaluatePostfix(bad); }
        catch (const exception&) { rejected = true; }
        assert(rejected);
    }
    matrix<int> sample(vector<vector<int>>{{1,2}});
    assert(sample.numcols() == 2 && sample[0][1] == 2);
    Node* head = nullptr;
    assert(!insertAtdesired(head, 1, 2));
    assert(insertAtdesired(head, 10, 1));
    assert(insertAtdesired(head, 30, 2));
    assert(insertAtdesired(head, 20, 2));
    assert(!insertAtdesired(head, 40, 0));
    assert(!insertAtdesired(head, 40, 5));
    for (int value : {10,20,30}) {
        assert(head && head->data == value);
        Node* old = head;
        head = head->next;
        delete old;
    }
    assert(!head);
    vector<vector<int>> cases = {{}, {0}, {2,1,2,0}, {INT_MAX,0,1}, {-2,4,-2,INT_MIN}};
    for (auto input : cases) {
        auto expected = input;
        sort(expected.begin(), expected.end());
        auto other = input;
        auto merged = input;
        vector<int> buffer(input.size());
        mergeSort(merged.data(), buffer.data(), 0, static_cast<int>(merged.size()) - 1);
        assert(merged == expected);
        countingSort(input);
        radixSort(other);
        assert(input == expected && other == expected);
    }
    cout << "Edge tests passed\n";
}
