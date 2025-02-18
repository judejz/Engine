#include "observer_list.h"
#include <gtest/gtest.h>

TEST(ObserverListTest, ObserverList) {
    keels::ObserverList<int> list;
    for (int i = 0; i < 10; i++) {
        list.add(i);
    }
    auto it  = list.begin();
    for (int i=0; i < 10 && it != list.end(); i++, it++) {
    EXPECT_EQ(*it, i);
    }

    for (int i = 9; i >= 0; i--) {
        EXPECT_TRUE(list.remove(i));
        it = list.begin();
        for (int j = 0; j < i && it != list.end(); j++, it++) {
            EXPECT_EQ(*it, j);
        }
    }
}

TEST(ObserverListTest, HashedObserverList) {
    keels::HashedObserverList<int> list;
    for (int i = 0; i < 10; i++) {
        list.add(i);
    }

    auto it = list.begin();
    for (int i = 0; i < 10 && it != list.end(); i++, it++) {
        EXPECT_EQ(*it, i);
    }

    for (int i = 9; i >= 0; i--) {
        EXPECT_TRUE(list.remove(i));
        it = list.begin();
        for (int j = 0; j < i && it != list.end(); j++, it++) {
            EXPECT_EQ(*it, j);
        }
    }

    list.add(0);
    for (int i = 0; i < 10; ++i) {
        list.add(1);
    }
    list.add(2);

    it = list.begin();
    for (int i = 0; it != list.end(); i++, it++) {
        EXPECT_EQ(*it, i);
        EXPECT_LT(i, 3);
    }

    for (int i = 2; i >= 0; i--) {
        EXPECT_TRUE(list.remove(i));
        it = list.begin();
        for (int j = 0; it != list.end(); j++, it++) {
            EXPECT_EQ(*it, (i != 0 ? j : 1));
            EXPECT_LT(j, 3);
        }
    }

    it = list.begin();
    EXPECT_EQ(*it, 1);
    it++;
    EXPECT_EQ(it, list.end());

    EXPECT_FALSE(list.isEmpty());
    for (int i = 0; i < 9; ++i) {
        EXPECT_TRUE(list.remove(1));
    }
    EXPECT_TRUE(list.isEmpty());
}

