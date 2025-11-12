#include "math_operations.h"
#include <gtest/gtest.h>

// Додавання двох позитивних чисел
TEST(AdditionTests, PositiveNumbers) {
    EXPECT_EQ(add(2, 3), 5);
}

// Додавання від'ємних чисел
TEST(AdditionTests, NegativeNumbers) {
    EXPECT_EQ(add(-2, -3), -5);
}

// Додавання нуля
TEST(AdditionTests, WithZero) {
    EXPECT_EQ(add(0, 5), 5);
    EXPECT_EQ(add(5, 0), 5);
}

// Додавання великого числа
TEST(AdditionTests, LargeNumber) {
    EXPECT_EQ(add(1000000000, 1), 1000000001);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}