#include <gtest/gtest.h>

// Sample function to test (normally included from a header file)
int Add(int a, int b) {
    return a + b;
}

// TEST(TestSuiteName, TestName)
TEST(MathTest, HandlesPositiveNumbers) {
    EXPECT_EQ(Add(2, 3), 5);
    EXPECT_EQ(Add(10, 20), 30);
}

TEST(MathTest, HandlesNegativeNumbers) {
    EXPECT_EQ(Add(-2, -3), -5);
    ASSERT_NE(Add(-2, 3), 0); // ASSERT stops the test immediately if it fails
}

// Note: You can omit main() if you link against the `GTest::gtest_main` library
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
