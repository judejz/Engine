#include "persistent_hash_map.h"
#include <string>
#include <vector>
#include <gtest/gtest.h>

namespace keels {
    class MockKey {
    public:
        MockKey(int hashCode, const std::string& payload)
            : hashCode_(hashCode), payload_(payload) {}

        bool operator==(const MockKey& other) const {
            return payload_ == other.payload_;
        }

        int hashCode() const { return hashCode_; }

    private:
        int hashCode_;
        std::string payload_;
    };
} // namespace keels

namespace std {
    template <>
    struct hash<keels::MockKey> {
        std::size_t operator()(const keels::MockKey& key) const {
            return std::hash<int>{}(key.hashCode());
        }
    };
} // namespace std

TEST(PersistentHashMapTest, SimpleTest) {
    std::vector<keels::PersistentHashMap<std::string, int>> maps;
    maps.push_back(keels::PersistentHashMap<std::string, int>());
    for (int i = 0; i < 50; i++) {
        maps.push_back(maps.back().Put("key:" + std::to_string(i), i));
    }

    for (size_t i = 1; i < maps.size(); i++) {
        const keels::PersistentHashMap<std::string, int>& m = maps[i];
        for (size_t j = 0; j < i; j++) {
            auto value = m["key:" + std::to_string(j)];
            ASSERT_TRUE(value.has_value());
            EXPECT_EQ(static_cast<size_t>(value.value()), j);
        }
    }
}

TEST(PersistentHashMapTest, HashCollisions) {
    keels::MockKey key1(1, "key:1");
    keels::MockKey key2(0 | (1 << 5), "key:2");
    keels::MockKey key3(1, "key:3");
    keels::MockKey key4((1 | (1 << 5)), "key:4");

    keels::PersistentHashMap<keels::MockKey, std::string> map = keels::PersistentHashMap<keels::MockKey, std::string>()
        .Put(key1, "a")
        .Put(key2, "b")
        .Put(key3, "c");

    auto val1 = map[key1];
    ASSERT_TRUE(val1.has_value());
    EXPECT_EQ(val1.value(), "a");

    auto val2 = map[key2];
    ASSERT_TRUE(val2.has_value());
    EXPECT_EQ(val2.value(), "b");

    auto val3 = map[key3];
    ASSERT_TRUE(val3.has_value());
    EXPECT_EQ(val3.value(), "c");

    keels::PersistentHashMap<keels::MockKey, std::string> map2 = map.Put(key4, "d");
    auto val4 = map2[key4];
    ASSERT_TRUE(val4.has_value());
    EXPECT_EQ(val4.value(), "d");

    keels::PersistentHashMap<keels::MockKey, std::string> map3 = map2
        .Put(key1, "updated(a)")
        .Put(key2, "updated(b)")
        .Put(key3, "updated(c)")
        .Put(key4, "updated(d)");

    EXPECT_EQ(map3[key1].value(), "updated(a)");
    EXPECT_EQ(map3[key2].value(), "updated(b)");
    EXPECT_EQ(map3[key3].value(), "updated(c)");
    EXPECT_EQ(map3[key4].value(), "updated(d)");
}

TEST(PersistentHashMapTest, InflationOfNodes) {
    std::vector<keels::PersistentHashMap<keels::MockKey, int>> maps = {};
    maps.push_back(keels::PersistentHashMap<keels::MockKey, int>());
    for (int i = 0; i < 32 * 32; i++) {
        maps.push_back(maps.back().Put(keels::MockKey(i, std::to_string(i)), i));
    }
    for (int i = 0; i < static_cast<int>(maps.size()); i++) {
        keels::PersistentHashMap<keels::MockKey, int> m = maps[i];
        for (int j = 0; j < i; j++) {
            EXPECT_EQ(m[keels::MockKey(j, std::to_string(j))].value(), j);
        }
    }
}

