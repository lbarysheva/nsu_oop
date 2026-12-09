#include <gtest/gtest.h>
#include <stdexcept>
#include "BitArray.h"

TEST(BitArray, DefaultIsEmpty) {
    BitArray a;
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(a.none());
    EXPECT_EQ(a.to_string(), "");
    a.set();
    a.reset();
    EXPECT_TRUE((~a).empty());
}

TEST(BitArray, ConstructorWithValue) {
    EXPECT_EQ(BitArray(4, 5).to_string(), "0101");
    EXPECT_EQ(BitArray(2, 7).count(), 2);
    EXPECT_EQ(BitArray(100, 1).count(), 1);
    EXPECT_TRUE(BitArray(0, 5).empty());
    EXPECT_THROW(BitArray(-1), std::invalid_argument);
}

TEST(BitArray, CopyAssignSwap) {
    BitArray a(4, 5);
    BitArray b(a);
    EXPECT_TRUE(a == b);
    b.set(1);
    EXPECT_TRUE(a != b);
    b = a;
    EXPECT_TRUE(a == b);
    b = b;
    EXPECT_TRUE(a == b);
    BitArray c;
    BitArray empty_copy(c);
    EXPECT_TRUE(empty_copy.empty());
    c.swap(a);
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(c.to_string(), "0101");
    EXPECT_FALSE(a == c);
}

TEST(BitArray, ResizeAndClear) {
    BitArray a(3, 2);
    a.resize(130, true);
    EXPECT_EQ(a.size(), 130);
    EXPECT_EQ(a.count(), 128);
    a.resize(2);
    EXPECT_EQ(a.to_string(), "10");
    a.resize(5);
    EXPECT_EQ(a.to_string(), "00010");
    a.resize(0);
    EXPECT_TRUE(a.empty());
    a.resize(3, true);
    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_THROW(a.resize(-1), std::invalid_argument);
}

TEST(BitArray, PushBack) {
    BitArray a;
    for (int i = 0; i < 200; ++i) {
        a.push_back(i % 2 == 0);
    }
    EXPECT_EQ(a.size(), 200);
    EXPECT_EQ(a.count(), 100);
    a.set();
    a.clear();
    a.push_back(false);
    EXPECT_TRUE(a.none());
}

TEST(BitArray, SetResetAccess) {
    BitArray a(70);
    a.set(69);
    EXPECT_TRUE(a[69]);
    EXPECT_TRUE(a.any());
    a.reset(69);
    EXPECT_FALSE(a[69]);
    a.set(3).set(3, false);
    EXPECT_TRUE(a.none());
    a.set();
    EXPECT_EQ(a.count(), 70);
    a.reset();
    EXPECT_EQ(a.count(), 0);
    EXPECT_THROW(a.set(70), std::out_of_range);
    EXPECT_THROW(a.reset(-1), std::out_of_range);
    EXPECT_THROW(a[70], std::out_of_range);
}

TEST(BitArray, BitOperations) {
    BitArray a(4, 12), b(4, 10);
    EXPECT_EQ((a & b).to_string(), "1000");
    EXPECT_EQ((a | b).to_string(), "1110");
    EXPECT_EQ((a ^ b).to_string(), "0110");
    EXPECT_EQ((~a).to_string(), "0011");
    BitArray c(5);
    EXPECT_THROW(a &= c, std::invalid_argument);
    EXPECT_THROW(a |= c, std::invalid_argument);
    EXPECT_THROW(a ^= c, std::invalid_argument);
    EXPECT_THROW(a & c, std::invalid_argument);
    EXPECT_THROW(a | c, std::invalid_argument);
    EXPECT_THROW(a ^ c, std::invalid_argument);
}

TEST(BitArray, Shifts) {
    BitArray a(5, 3);
    EXPECT_EQ((a << 2).to_string(), "01100");
    EXPECT_EQ((a >> 1).to_string(), "00001");
    EXPECT_EQ((a << 0).to_string(), "00011");
    EXPECT_TRUE((a << 100).none());
    EXPECT_TRUE((a >> 2147483647).none());
    EXPECT_THROW(a <<= -1, std::invalid_argument);
    EXPECT_THROW(a >>= -1, std::invalid_argument);
}

TEST(BitArray, PushBackOverflow) {
    BitArray a(2147483647);
    EXPECT_THROW(a.push_back(true), std::length_error);
}

TEST(BitArray, AssignByIndex) {
    BitArray a(16);
    a[3] = true;
    EXPECT_TRUE(a[3]);
    EXPECT_EQ(a.count(), 1);
    EXPECT_EQ(a.to_string(), "0000000000001000");
    a[3] = false;
    EXPECT_TRUE(a.none());
    a[15] = true;
    a[0] = a[15];
    EXPECT_TRUE(a[0]);
    a[1] = a[2];
    EXPECT_FALSE(a[1]);
    a[15] = a[0] = false;
    EXPECT_TRUE(a.none());
    EXPECT_THROW(a[16] = true, std::out_of_range);
    EXPECT_THROW(a[-1] = true, std::out_of_range);
    const BitArray c(4, 5);
    EXPECT_TRUE(c[0]);
}