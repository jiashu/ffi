/*
 * Tests for C++ Any wrapper
 */

#include <ffi/any.hpp>
#include <cassert>
#include <iostream>

using namespace ffi;

void test_any_int() {
    Any any(42);
    assert(any.is_int());
    assert(any.cast<int64_t>() == 42);
    assert(any.cast<int32_t>() == 42);
    
    Any any2(static_cast<int64_t>(100));
    assert(any2.cast<int64_t>() == 100);
    
    std::cout << "Any int test passed\n";
}

void test_any_float() {
    Any any(3.14);
    assert(any.is_float());
    assert(any.cast<double>() == 3.14);
    
    Any any2(2.5f);
    assert(any2.is_float());
    assert(any2.cast<float>() == 2.5f);
    
    std::cout << "Any float test passed\n";
}

void test_any_string() {
    Any any("hello");
    assert(any.is_string());
    assert(any.cast<std::string>() == "hello");
    assert(std::string(any.cast<const char*>()) == "hello");
    
    std::string str = "world";
    Any any2(str);
    assert(any2.cast<std::string>() == "world");
    
    std::cout << "Any string test passed\n";
}

void test_any_none() {
    Any any;
    assert(any.is_none());
    
    Any any2(nullptr);
    assert(any2.is_none());
    
    std::cout << "Any none test passed\n";
}

void test_any_copy() {
    Any any1(42);
    Any any2(any1);
    assert(any2.cast<int64_t>() == 42);
    
    Any any3("test");
    Any any4 = any3;
    assert(any4.cast<std::string>() == "test");
    
    std::cout << "Any copy test passed\n";
}

void test_any_move() {
    Any any1(42);
    Any any2(std::move(any1));
    assert(any2.cast<int64_t>() == 42);
    assert(any1.is_none());  // Moved from
    
    std::cout << "Any move test passed\n";
}

int main() {
    test_any_int();
    test_any_float();
    test_any_string();
    test_any_none();
    test_any_copy();
    test_any_move();
    
    std::cout << "All Any tests passed!\n";
    return 0;
}
