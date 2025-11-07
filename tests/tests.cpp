// tests/tests.cpp
#include <gtest/gtest.h>
#include "../include/rectangle.h"
#include "../include/romb.h"
#include "../include/trapecia.h"
#include "../include/array.h"
#include <memory>

// --- Point tests ---
TEST(PointTest, DefaultConstructor) {
    Point<int> p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point<int> p(3, -5);
    EXPECT_EQ(p.x, 3);
    EXPECT_EQ(p.y, -5);
}

TEST(PointTest, Equality) {
    Point<int> p1(2, 4), p2(2, 4), p3(2, 5);
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

// --- Rectangle tests ---
TEST(RectangleTest, DefaultConstructor) {
    Rectangle<int> r;
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 0.0);
}

TEST(RectangleTest, ParameterizedConstructor) {
    Rectangle<int> r(4, 6);
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 24.0);
}

TEST(RectangleTest, Centroid) {
    Rectangle<int> r(10, 8);
    Point<int> c = r.centroid();
    EXPECT_EQ(c.x, 0);
    EXPECT_EQ(c.y, 0);
}

TEST(RectangleTest, Vertices) {
    Rectangle<int> r(2, 4);
    size_t count;
    auto verts = r.getVertices(count);
    ASSERT_EQ(count, 4);
    EXPECT_EQ(verts[0]->x, 1); EXPECT_EQ(verts[0]->y, 2);
    EXPECT_EQ(verts[1]->x, -1); EXPECT_EQ(verts[1]->y, 2);
    EXPECT_EQ(verts[2]->x, -1); EXPECT_EQ(verts[2]->y, -2);
    EXPECT_EQ(verts[3]->x, 1); EXPECT_EQ(verts[3]->y, -2);
}

TEST(RectangleTest, Equality) {
    Rectangle<int> r1(4, 6), r2(4, 6), r3(2, 6);
    EXPECT_TRUE(r1 == r2);
    EXPECT_FALSE(r1 == r3);
}

TEST(RectangleTest, Clone) {
    Rectangle<int> r(6, 8);
    auto clone = r.clone();
    EXPECT_DOUBLE_EQ(static_cast<double>(*clone), 48.0);
    EXPECT_TRUE(r == *clone);
}

// --- Romb tests ---
TEST(RombTest, DefaultConstructor) {
    Romb<int> r;
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 0.0);
}

TEST(RombTest, ParameterizedConstructor) {
    Romb<int> r(6, 8);
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 24.0);
}

TEST(RombTest, Centroid) {
    Romb<int> r(10, 4);
    Point<int> c = r.centroid();
    EXPECT_EQ(c.x, 0);
    EXPECT_EQ(c.y, 0);
}

TEST(RombTest, Vertices) {
    Romb<int> r(4, 6);
    size_t count;
    auto verts = r.getVertices(count);
    ASSERT_EQ(count, 4);
    EXPECT_EQ(verts[0]->x, 2); EXPECT_EQ(verts[0]->y, 0);
    EXPECT_EQ(verts[1]->x, 0); EXPECT_EQ(verts[1]->y, 3);
    EXPECT_EQ(verts[2]->x, -2); EXPECT_EQ(verts[2]->y, 0);
    EXPECT_EQ(verts[3]->x, 0); EXPECT_EQ(verts[3]->y, -3);
}

TEST(RombTest, Equality) {
    Romb<int> r1(6, 8), r2(6, 8), r3(6, 10);
    EXPECT_TRUE(r1 == r2);
    EXPECT_FALSE(r1 == r3);
}

// --- Trapecia tests ---
TEST(TrapeciaTest, DefaultConstructor) {
    Trapecia<int> t;
    EXPECT_DOUBLE_EQ(static_cast<double>(t), 0.0);
}

TEST(TrapeciaTest, Area) {
    Trapecia<int> t(4, 8, 4); // top=4, bottom=8, height=4
    EXPECT_DOUBLE_EQ(static_cast<double>(t), 24.0); // (4+8)*4/2 = 24
}

TEST(TrapeciaTest, Vertices) {
    Trapecia<int> t(2, 6, 4);
    size_t count;
    auto verts = t.getVertices(count);
    ASSERT_EQ(count, 4);
    EXPECT_EQ(verts[0]->x, -3); EXPECT_EQ(verts[0]->y, -2);
    EXPECT_EQ(verts[1]->x,  3); EXPECT_EQ(verts[1]->y, -2);
    EXPECT_EQ(verts[2]->x,  1); EXPECT_EQ(verts[2]->y,  2);
    EXPECT_EQ(verts[3]->x, -1); EXPECT_EQ(verts[3]->y,  2);
}

TEST(TrapeciaTest, Centroid) {
    Trapecia<int> t(4, 4, 4); // actually a rectangle
    Point<int> c = t.centroid();
    EXPECT_EQ(c.x, 0);
    EXPECT_EQ(c.y, 0);
}

// --- Array tests ---
TEST(ArrayTest, PushBackAndAccess) {
    Array<int> arr;
    arr.push_back(10);
    arr.push_back(20);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
}

TEST(ArrayTest, RemoveMiddle) {
    Array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    arr.remove(1);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);
}

TEST(ArrayTest, RemoveFirst) {
    Array<int> arr;
    arr.push_back(10);
    arr.push_back(20);
    arr.remove(0);
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], 20);
}

TEST(ArrayTest, RemoveLast) {
    Array<int> arr;
    arr.push_back(100);
    arr.push_back(200);
    arr.remove(1);
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr[0], 100);
}

// --- Polymorphism tests ---
TEST(PolymorphismTest, MixedFigures) {
    Array<std::shared_ptr<Figure<int>>> figures;
    figures.push_back(std::make_shared<Rectangle<int>>(4, 6));
    figures.push_back(std::make_shared<Romb<int>>(6, 8));
    figures.push_back(std::make_shared<Trapecia<int>>(4, 8, 4));

    ASSERT_EQ(figures.size(), 3);
    EXPECT_DOUBLE_EQ(static_cast<double>(*figures[0]), 24.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(*figures[1]), 24.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(*figures[2]), 24.0);

    double total = 0.0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total += static_cast<double>(*figures[i]);
    }
    EXPECT_DOUBLE_EQ(total, 72.0);
}

TEST(PolymorphismTest, CloneAndCompare) {
    auto original = std::make_shared<Rectangle<int>>(10, 4);
    auto clone_ptr = original->clone();
    Rectangle<int>* clone_rect = dynamic_cast<Rectangle<int>*>(clone_ptr.get());
    ASSERT_NE(clone_rect, nullptr);
    EXPECT_TRUE(*original == *clone_rect);
}

// --- Edge cases ---
TEST(RectangleTest, ZeroSize) {
    Rectangle<int> r(0, 0);
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 0.0);
}

TEST(RombTest, OneDiagonalZero) {
    Romb<int> r(0, 10);
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 0.0);
}

TEST(TrapeciaTest, ZeroHeight) {
    Trapecia<int> t(4, 8, 0);
    EXPECT_DOUBLE_EQ(static_cast<double>(t), 0.0);
}