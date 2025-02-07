#include "persistent_hash_map.h"
#include <string>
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

    template class TrieNode<MockKey, std::string>;
    template class FullNode<MockKey, std::string>;
    template class CompressedNode<MockKey, std::string>;

    TEST(PersistentHashMapTest, SimpleTest) {
        std::vector<PersistentHashMap<std::string, int>> maps;
        maps.push_back(PersistentHashMap<std::string, int>());
        for (int i = 0; i < 50; i++) {
            maps.push_back(maps.back().Put("key:" + std::to_string(i), i));
        }

        for (size_t i = 1; i < maps.size(); i++) {
            const PersistentHashMap<std::string, int>& m = maps[i];
            for (size_t j = 0; j < i; j++) {
                auto value = m["key:" + std::to_string(j)];
                ASSERT_TRUE(value.has_value());
                EXPECT_EQ(static_cast<size_t>(value.value()), j);
            }
        }
    }

    // TODO
//    TEST(PersistentHashMapTest, HashCollisions) {
//        MockKey key1(1, "key:1");
//        MockKey key2(0 | (1 << 5), "key:2");
//        MockKey key3(1, "key:3");
//        MockKey key4((1 | (1 << 5)), "key:4");
//
//        PersistentHashMap<MockKey, std::string> map = PersistentHashMap<MockKey, std::string>()
//            .Put(key1, "a")
//            .Put(key2, "b")
//            .Put(key3, "c");
//
//        auto val1 = map[key1];
//        ASSERT_TRUE(val1.has_value());
//        EXPECT_EQ(val1.value(), "a");
//
//        auto val2 = map[key2];
//        ASSERT_TRUE(val2.has_value());
//        EXPECT_EQ(val2.value(), "b");
//
//        auto val3 = map[key3];
//        ASSERT_TRUE(val3.has_value());
//        EXPECT_EQ(val3.value(), "c");
//
//        PersistentHashMap<MockKey, std::string> map2 = map.Put(key4, "d");
//        auto val4 = map2[key4];
//        ASSERT_TRUE(val4.has_value());
//        EXPECT_EQ(val4.value(), "d");
//
//        PersistentHashMap<MockKey, std::string> map3 = map2
//            .Put(key1, "updated(a)")
//            .Put(key2, "updated(b)")
//            .Put(key3, "updated(c)")
//            .Put(key4, "updated(d)");
//
//        EXPECT_EQ(map3[key1].value(), "updated(a)");
//        EXPECT_EQ(map3[key2].value(), "updated(b)");
//        EXPECT_EQ(map3[key3].value(), "updated(c)");
//        EXPECT_EQ(map3[key4].value(), "updated(d)");
//    }
} // namespace keels

namespace std {
    template <>
    struct hash<keels::MockKey> {
        size_t operator()(const keels::MockKey& key) const {
            return hash<int>{}(key.hashCode());
        }
    };
} // namespace std
