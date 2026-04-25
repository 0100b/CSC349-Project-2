#include "algorithms.h"
#include <cassert>
#include <iostream>
#include <vector>
// -----------------------------------------------------------------------------
// Helper: determine whether a portion of the sequence contains duplicates
// Pseudocode idea:
// 1. Look through the selected portion of the sequence from left to right.
// 2. Compare each value with the one immediately before it.
// 3. If two neighboring values are the same, then this portion is not distinct.
// 4. Otherwise, this portion is distinct.
// // -----------------------------------------------------------------------------
bool all_distinct(const std::vector<int> &A, int left, int right)
{
    // TODO: move through the subarray from left to right
    // TODO: compare each value to the previous one
    // TODO: return false if a duplicate is found
    // TODO: return true if no duplicates are found
    int nxt = 0;
    for (int i = left; i < right; i++)
    {
        if (nxt < right)
        {
            nxt = i + 1;
        }
        if (A[i] == A[nxt])
        {
            return false;
        }
    }

    return true;
}

// -----------------------------------------------------------------------------
// Part 1: Linear search
//
// Pseudocode idea:
// 1. Start at the beginning of the sequence.
// 2. Compare each value with the next value in the sequence.
// 3. When the difference is larger than expected, the missing value lies there.
// 4. Return that missing value.
// -----------------------------------------------------------------------------
int find_missing_linear(const std::vector<int> &A)
{
    int cur = 0;
    int nxt = 0;
    int d = 1; // difference
    int expected = A[cur] + d;

    while (cur < A.size())
    {
        if (nxt < A.size())
        {
            nxt = cur + 1;
        }

        if (abs(A[nxt] - A[cur]) > 1)
        {
            return expected;
        }

        cur += 1;
        expected = A[cur] + d;
    }

    return expected;
}

// -----------------------------------------------------------------------------
// Part 2 helper: binary-search-based search on a distinct subarray
//
// Pseudocode idea:
// 1. Work with the current left and right boundaries.
// 2. Repeatedly look at the middle position.
// 3. Decide whether the left side still matches the expected consecutive pattern.
// 4. If it does, continue searching in the right half.
// 5. Otherwise, continue searching in the left half.
// 6. When only one position remains, determine the missing value from that spot.
// -----------------------------------------------------------------------------
int binary_missing_distinct(const std::vector<int> &A, int left, int right) // this function assumes the difference is always 1
{
    if (right == left + 1)
    {
        return A[left] + 1;
    }

    int mid = (left + right) / 2; // mid idx
    int expected = A[left] + (mid - left);
    if (A[mid] > expected)
    {
        right = mid;
        return binary_missing_distinct(A, left, right);
    }
    else
    {
        left = mid;
        return binary_missing_distinct(A, left, right);
    }
}

// -----------------------------------------------------------------------------
// Part 3 helper: divide-and-conquer search for the general case
//
// Pseudocode idea:
// 1. First handle the smallest subproblems directly.
// 2. If the current portion happens to have all distinct values, use the faster
//    binary-search-based method.
// 3. Otherwise, split the current portion into two smaller parts.
// 4. Recursively search the left part.
// 5. If the answer was not found there, check the gap between the two parts.
// 6. If needed, recursively search the right part.
// -----------------------------------------------------------------------------
int general_missing_recursive(const std::vector<int> &A, int left, int right)
{
    assert(!A.empty());
    if (left >= right)
    {
        return -1;
    }
    if (right == left + 1)
    {
        if (A[right] > A[left] + 1)
        {
            return A[left] + 1;
        };
        return -1;
    }
    if (all_distinct(A, left, right))
    {
        return binary_missing_distinct(A, left, right);
    }
    int mid = (left + right) / 2;
    int left_half = general_missing_recursive(A, left, mid);

    if (left_half != -1)
    {
        return left_half;
    }

    if (A[mid + 1] > A[mid] + 1)
    {
        return A[mid] + 1;
    }

    int right_half = general_missing_recursive(A, mid + 1, right);
    return right_half;
}

// // -----------------------------------------------------------------------------
// // Public wrapper for Part 2
// //
// // Pseudocode idea:
// // 1. Run the distinct-elements algorithm on the entire sequence.
// // -----------------------------------------------------------------------------
int find_missing_distinct(const std::vector<int> &A)
{
    // TODO: call the binary-search-based helper on the full array
    int left = 0;
    int right = A.size() - 1;

    return binary_missing_distinct(A, left, right);
}

// // -----------------------------------------------------------------------------
// // Public wrapper for Part 3
// //
// // Pseudocode idea:
// // 1. Run the general divide-and-conquer algorithm on the entire sequence.
// // -----------------------------------------------------------------------------
int find_missing_general(const std::vector<int> &A)
{
    // TODO: call the general recursive helper on the full array
    int left = 0;
    int right = A.size() - 1;

    return general_missing_recursive(A, left, right);
}

// // -----------------------------------------------------------------------------
// // Final combined algorithm
// //
// // Pseudocode idea:
// // 1. Check whether the full sequence is distinct.
// // 2. If it is, use the binary-search-based algorithm.
// // 3. Otherwise, use the general divide-and-conquer algorithm.
// // -----------------------------------------------------------------------------
int find_missing_element(const std::vector<int> &A)
{
    // TODO: decide whether the full sequence is distinct
    // TODO: use the distinct-elements algorithm when it is safe
    assert(!A.empty());

    int left = 0;
    int right = A.size() - 1;

    if (all_distinct(A, left, right))
    {
        return find_missing_distinct(A);
    }

    return find_missing_general(A);
    // TODO: otherwise use the general divide-and-conquer algorithm
}
