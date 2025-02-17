#include "collections.h"
#include <gtest/gtest.h>

#include <random>
#include <algorithm>
#include <iostream>

namespace keels {
    class OrderedComparable {
    public:
        OrderedComparable(int64_t id, int64_t order) : id(id), order(order) {}
        
        bool operator<(const OrderedComparable& other) const {
            return (id < other.id) || (id == other.id && order < other.order);
        }
        
        bool operator>(const OrderedComparable& other) const {
            return !(*this < other);
        }

        bool operator==(const OrderedComparable& other) const {
            return id == other.id && order == other.order;
        }

        bool operator!=(const OrderedComparable& other) const {
            return !(*this == other);
        }

        int64_t compareTo(const OrderedComparable& other) const {
            return (id - other.id);
        }
        
        std::string toString() const {
            std::stringstream ss;
            ss << "OrderedComparable[" << id << "," << order << "]";
            return ss.str();
        }

        int64_t getId() const {
            return id;
        }

        int64_t getOrder() const {
            return order;
        }
    private:
        int64_t id;
        int64_t order;
    };
} // namespace keels

using namespace keels;

TEST(CollectionsTest, ListEquals) {
    std::vector<int64_t> listA = {1, 2,  3};
    std::vector<int64_t> listB = {1, 2,  3};
    std::vector<int64_t> listC = {1, 2};
    std::vector<int64_t> listD = {3, 2, 1};

    std::optional<std::vector<int64_t>> listAOpt = listA;
    std::optional<std::vector<int64_t>> listBOpt = listB;
    std::optional<std::vector<int64_t>> listCOpt = listC;
    std::optional<std::vector<int64_t>> listDOpt = listD;

    EXPECT_EQ(listEquals<int64_t>(std::nullopt, std::nullopt), true);
    EXPECT_EQ(listEquals<int64_t>(listAOpt, std::nullopt), false);
    EXPECT_EQ(listEquals<int64_t>(std::nullopt, listB), false);
    EXPECT_EQ(listEquals<int64_t>(listAOpt, listAOpt), true);
    EXPECT_EQ(listEquals<int64_t>(listAOpt, listBOpt), true);
    EXPECT_EQ(listEquals<int64_t>(listAOpt, listCOpt), false);
    EXPECT_EQ(listEquals<int64_t>(listAOpt, listDOpt), false);
}

TEST(CollectionsTest, SetEquals) {
    std::set<int64_t> setA = {1, 2, 3};
    std::set<int64_t> setB = {1, 2, 3};
    std::set<int64_t> setC = {1, 2};
    std::set<int64_t> setD = {3, 2, 1};

    std::optional<std::set<int64_t>> setAOpt = setA;
    std::optional<std::set<int64_t>> setBOpt = setB;
    std::optional<std::set<int64_t>> setCOpt = setC;
    std::optional<std::set<int64_t>> setDOpt = setD;

    EXPECT_EQ(setEquals<int64_t>(std::nullopt, std::nullopt), true);
    EXPECT_EQ(setEquals<int64_t>(setAOpt, std::nullopt), false);
    EXPECT_EQ(setEquals<int64_t>(std::nullopt, setBOpt), false);
    EXPECT_EQ(setEquals<int64_t>(setAOpt, setAOpt), true);
    EXPECT_EQ(setEquals<int64_t>(setAOpt, setBOpt), true);
    EXPECT_EQ(setEquals<int64_t>(setAOpt, setCOpt), false);
    EXPECT_EQ(setEquals<int64_t>(setAOpt, setDOpt), true);
}

TEST(CollectionsTest, MapEquals) {
    std::map<int64_t, int64_t> mapA = {{1, 1}, {2, 2}, {3, 3}};
    std::map<int64_t, int64_t> mapB = {{1, 1}, {2, 2}, {3, 3}};
    std::map<int64_t, int64_t> mapC = {{1, 1}, {2, 2}};
    std::map<int64_t, int64_t> mapD = {{3, 3}, {2, 2}, {1, 1}};
    std::map<int64_t, int64_t> mapE = {{3, 1}, {2, 2}, {1, 3}};

    std::optional<std::map<int64_t, int64_t>> mapAOpt = mapA;
    std::optional<std::map<int64_t, int64_t>> mapBOpt = mapB;
    std::optional<std::map<int64_t, int64_t>> mapCOpt = mapC;
    std::optional<std::map<int64_t, int64_t>> mapDOpt = mapD;
    std::optional<std::map<int64_t, int64_t>> mapEOpt = mapE;

    EXPECT_EQ((mapEquals<int64_t, int64_t>(std::nullopt, std::nullopt)), true);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(mapAOpt, std::nullopt)), false);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(std::nullopt, mapBOpt)), false);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(mapAOpt, mapAOpt)), true);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(mapAOpt, mapBOpt)), true);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(mapAOpt, mapCOpt)), false);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(mapAOpt, mapDOpt)), true);
    EXPECT_EQ((mapEquals<int64_t, int64_t>(mapAOpt, mapEOpt)), false);
}

TEST(CollectionsTest, binarySearch) {

    std::vector<int64_t> items = {1, 2, 3};
    EXPECT_EQ(binarySearch<int64_t>(items, 1), 0);
    EXPECT_EQ(binarySearch<int64_t>(items, 2), 1);
    EXPECT_EQ(binarySearch<int64_t>(items, 3), 2);
    EXPECT_EQ(binarySearch<int64_t>(items, 12), -1);
}

TEST(CollectionsTest, MergeSortRandom) {
    std::random_device rd;
    std::mt19937 random(rd());
    for (int64_t i = 0; i < 250; i += 1) {
        std::vector<int64_t> list(i);
        std::generate(list.begin(), list.end(), [&] { return random() % i; });     
        mergeSort<int64_t>(list);
        for (int64_t j = 1; j < i; j++) {
            EXPECT_TRUE(list[j - 1] <= list[j]);
        }
    }
}

TEST(CollectionsTest, MergeSortPreservesOrder) {
    auto rng = std::mt19937{std::random_device{}()};
    for (int64_t size : {8, 50, 511, 512, 513}) {
        std::vector<OrderedComparable> list;
        for (int64_t i = 0; i < size; ++i) {
            int64_t id = std::uniform_int_distribution<>(0, size >> 2)(rng);
            list.push_back(OrderedComparable(id, i));
        }
        mergeSort<OrderedComparable>(list);
        OrderedComparable prev = list[0];
        for (int64_t i = 1; i < size; ++i) {
            OrderedComparable next = list[i];
            EXPECT_TRUE(prev.getId() <= next.getId());
            if (next.getId() == prev.getId()) {
                EXPECT_TRUE(prev.getOrder() <= next.getOrder());
            }  
            prev = next;
        }
        std::vector<OrderedComparable> copyCopy = list;
        int64_t min = size >> 2;
        int64_t max = size - min;
        mergeSort<OrderedComparable>(list, min, max, [](const OrderedComparable&a, const OrderedComparable&b){
            return b.compareTo(a);
        });
        prev = list[min];
        for (int64_t i = min + 1; i < max; ++i) {
            OrderedComparable next = list[i];
            EXPECT_TRUE(prev.getId() >= next.getId());
            if (next.getId() == prev.getId()) {
                EXPECT_TRUE(prev.getOrder() <= next.getOrder());
            }
            prev = next;
        }
        EXPECT_TRUE(std::equal(list.begin(), list.begin() + min, copyCopy.begin()));
        EXPECT_TRUE(std::equal(list.begin() + max, list.end(), copyCopy.begin() + max));
    }
}

TEST(CollectionsTest, MergeSortSpecialCases) {
    for (int64_t size : {511, 512, 513}) {
        std::vector<OrderedComparable> list;
        for (int64_t i = 0; i < size; ++i) {
            list.push_back(OrderedComparable(0, i));
        }
        mergeSort<OrderedComparable>(list); 
        for (int64_t i = 0; i < size; ++i) {
            EXPECT_TRUE(list[i].getOrder() == i);
        }

        list[0] = OrderedComparable(1, 0);
        for (int64_t i = 1; i < size; ++i) {
            list[i] = OrderedComparable(0, i);
        }
        mergeSort<OrderedComparable>(list);
        for (int64_t i = 0; i < size - 1; ++i)
            EXPECT_TRUE(list[i].getOrder() == i + 1);
        EXPECT_TRUE(list[size - 1].getOrder() == 0);
        
        
        for (int64_t i = 0; i < size - 1; ++i) {
            list[i] = OrderedComparable(0, i);
        }
        list[size - 1] = OrderedComparable(-1, size - 1);
        mergeSort<OrderedComparable>(list);
        EXPECT_TRUE(list[0].getOrder() == size - 1);
        for (int64_t i = 1; i < size; ++i) {
            EXPECT_TRUE(list[i].getOrder() == i - 1);
        }

        for (int64_t i = 0; i < size; ++i) {
            list[i] = OrderedComparable(size - 1 - i, i);
            }
        mergeSort<OrderedComparable>(list);
        for (int64_t i = 0; i < size; ++i) {
            EXPECT_TRUE(list[i].getId() == i);
            EXPECT_TRUE(list[i].getOrder() == size - 1 - i);
        }
    }
}