#ifndef FLUTTER_LIB_FOUNDATION_PERSISTENT_HASH_MAP_H_
#define FLUTTER_LIB_FOUNDATION_PERSISTENT_HASH_MAP_H_

#include <any>
#include <iostream>
#include <vector>
#include <memory>
#include <unordered_map>
#include <cassert>

namespace keels {
    template <typename K, typename V>
    class TrieNode : public std::enable_shared_from_this<TrieNode<K, V>> {
    public:
        static const int hashBitsPerLevel;
        static const int hashBitsPerLevelMask;

        static inline int TrieIndex(int hash, int bitIndex) {
            return (static_cast<unsigned int>(hash) >> bitIndex) & hashBitsPerLevelMask;
        }

        virtual std::shared_ptr<TrieNode<K, V>> Put(int bitIndex, const std::any& key, int keyHash, const std::optional<std::any>& value) = 0;

        virtual std::optional<std::any> Get(int bitIndex, const std::any& key, int keyHash) const = 0;

        virtual ~TrieNode() = default;
    };

    template <typename K, typename V>
    class CompressedNode;

    template <typename K, typename V>
    class FullNode : public TrieNode<K, V> {
    public:
        static const int numElements;

        std::vector<std::optional<std::shared_ptr<TrieNode<K, V>>>> descendants_;

        FullNode(const std::vector<std::optional<std::shared_ptr<TrieNode<K, V>>>>& descendants) : descendants_(descendants) {}

        std::shared_ptr<TrieNode<K, V>> Put(int bitIndex, const std::any& key, int keyHash, const std::optional<std::any>& value) override {
            int index = TrieNode<K, V>::TrieIndex(keyHash, bitIndex); // 计算索引
            auto node = descendants_[index].has_value()
                ? std::any_cast<std::shared_ptr<TrieNode<K, V>>>(descendants_[index].value())
                : std::make_shared<CompressedNode<K, V>>(0, CompressedNode<K, V>::emptyArray);

            auto newNode = node -> Put(bitIndex + TrieNode<K, V>::hashBitsPerLevel, key, keyHash, value);

            if (newNode == node) {
                return std::static_pointer_cast<TrieNode<K, V>>(this->shared_from_this());
            }

            auto newDescendants = descendants_;
            newDescendants[index] = newNode;
            return std::make_shared<FullNode<K, V>>(std::move(newDescendants));
        }

        std::optional<std::any> Get(int bitIndex, const std::any& key, int keyHash) const override {
            int index = TrieNode<K, V>::TrieIndex(keyHash, bitIndex);
            if (descendants_[index].has_value()) {
                return std::any_cast<std::shared_ptr<TrieNode<K, V>>>(descendants_[index].value())->Get(bitIndex + TrieNode<K, V>::hashBitsPerLevel, key, keyHash);
            }
            return std::nullopt;
        }
    };


    template <typename K, typename V>
    class HashCollisionNode : public TrieNode<K, V> {
    public:
        int hash_;

        std::vector<std::optional<std::any>> keyValuePairs_;

        HashCollisionNode(int hash, const std::vector<std::optional<std::any>>& keyValuePairs) : hash_(hash),keyValuePairs_(keyValuePairs) {}

        static std::shared_ptr<HashCollisionNode> FromCollision(int keyHash, const std::any& keyA, const std::optional<std::any>& valueA, const std::any& keyB, const std::optional<std::any>& valueB) {
            std::vector<std::optional<std::any>> list = {keyA, valueA, keyB, valueB};
            return std::make_shared<HashCollisionNode<K, V>>(keyHash, list);
        }

        int IndexOf(const std::any& key) const {
            int length = keyValuePairs_.size();
            for (int i = 0; i < length; i += 2) {
                if (std::any_cast<K>(keyValuePairs_[i].value()) == std::any_cast<K>(key)) {
                 return i;
                }
            }
            return -1;
        }

        std::shared_ptr<TrieNode<K, V>> Put(int bitIndex, const std::any& key, int keyHash, const std::optional<std::any>& value) override {
            if (keyHash == hash_) {
                int index = IndexOf(key);
                if (index != -1) {
                    auto newKeyValuePairs = keyValuePairs_;
                    newKeyValuePairs[index + 1] = value;
                    return std::make_shared<HashCollisionNode<K, V>>(keyHash, std::move(newKeyValuePairs));
                }
                int length = keyValuePairs_.size();
                std::vector<std::optional<std::any>> newArray(length + 2);
                for (int i = 0; i < length; i++) {
                    newArray[i] = keyValuePairs_[i];
                }
                newArray[length] = key;
                newArray[length + 1] = value;
                return std::make_shared<HashCollisionNode<K, V>>(keyHash, std::move(newArray));
            }
            return CompressedNode<K, V>::Single(bitIndex, hash_, std::static_pointer_cast<TrieNode<K, V>>(this->shared_from_this()))
                ->Put(bitIndex, key, keyHash, value);
        }

        std::optional<std::any> Get(int bitIndex, const std::any& key, int keyHash) const override {
            int index = IndexOf(key);
            if (index < 0) {
                return std::nullopt;
            }
            return keyValuePairs_[index + 1];
        }
    };

    template <typename K, typename V>
    class CompressedNode : public TrieNode<K, V> {
    public:
        static const std::vector<std::optional<std::any>>& emptyArray;

        int occupiedIndices;

        std::vector<std::optional<std::any>> keyValuePairs;

        CompressedNode() : occupiedIndices(0), keyValuePairs() {}

        CompressedNode(int occupiedIndices, const std::vector<std::optional<std::any>>& keyValuePairs)
            : occupiedIndices(occupiedIndices), keyValuePairs(keyValuePairs) {}

        inline int CompressedIndex(int bit) const {
            return __builtin_popcount(occupiedIndices & (bit - 1));
        }

        static std::shared_ptr<CompressedNode<K, V>> Single(int bitIndex, int keyHash, const std::shared_ptr<TrieNode<K, V>> node) {
            int bit = 1 << TrieNode<K, V>::TrieIndex(keyHash, bitIndex);
            std::vector<std::optional<std::any>> keyValuePairs(2, std::nullopt);
            keyValuePairs[1] = node;
            return std::make_shared<CompressedNode<K, V>>(bit, keyValuePairs);
        }

        // convert the node into FullNode
        std::shared_ptr<FullNode<K, V>> Inflate(int bitIndex) {
            std::vector<std::optional<std::shared_ptr<TrieNode<K, V>>>> nodes(FullNode<K, V>::numElements, std::nullopt);
            int srcIndex = 0;
            for (int dstIndex = 0; dstIndex < FullNode<K, V>::numElements; dstIndex++) {
                if (((static_cast<unsigned int>(occupiedIndices) >> dstIndex) & 1) != 0) {
                    auto keyOrNull = keyValuePairs[srcIndex];
                    if (!keyOrNull.has_value()) {
                        auto n = std::any_cast<std::shared_ptr<TrieNode<K, V>>>(keyValuePairs[srcIndex + 1].value());
                        nodes[dstIndex] = std::make_optional(n);
                    } else {
                        K key = std::any_cast<K>(keyOrNull.value());
                        nodes[dstIndex] = std::make_optional(std::make_shared<CompressedNode<K, V>>(0, emptyArray)
                            ->Put(bitIndex + TrieNode<K, V>::hashBitsPerLevel, keyOrNull.value(), std::hash<K>{}(key), keyValuePairs[srcIndex + 1]));
                    }
                    srcIndex += 2;
                }
            }

            return std::make_shared<FullNode<K, V>>(std::move(nodes));
        }

        std::shared_ptr<TrieNode<K, V>> ResolveCollision(
            int bitIndex,
            const std::any& existingKey,
            const std::optional<std::any>& existingValue,
            const std::any& newKey,
            int keyHash,
            const std::optional<std::any>& newValue
        ) {
            int existingKeyHash = std::hash<K>{}(std::any_cast<K>(existingKey));
            if (existingKeyHash == keyHash) {
                return HashCollisionNode<K, V>::FromCollision(keyHash, existingKey, existingValue, newKey, newValue);
            }
            return std::make_shared<CompressedNode<K, V>>(0, emptyArray)
                ->Put(bitIndex, existingKey, existingKeyHash, existingValue)
                ->Put(bitIndex, newKey, keyHash, newValue);
        }

        std::shared_ptr<TrieNode<K, V>> Put(int bitIndex, const std::any& key, int keyHash, const std::optional<std::any>& value) override {
            int bit = 1 << TrieNode<K, V>::TrieIndex(keyHash, bitIndex);
            int index = CompressedIndex(bit);
            // Index is occupied.
            if ((occupiedIndices & bit) != 0) {
                auto keyOrNull = keyValuePairs[2 * index];
                auto valueOrNode = keyValuePairs[2 * index + 1];
                // Is this a (null, trieNode) pair?
                if (!keyOrNull.has_value()) {
                    auto existingNode = std::any_cast<std::shared_ptr<TrieNode<K, V>>>(valueOrNode.value());
                    auto newNode = existingNode->Put(bitIndex + TrieNode<K, V>::hashBitsPerLevel, key, keyHash, value);
                    if (existingNode == newNode) {
                        return std::static_pointer_cast<TrieNode<K, V>>(this->shared_from_this());
                    }
                    auto newKeyValuePairs = keyValuePairs;
                    newKeyValuePairs[2 * index + 1] = newNode;
                    return std::make_shared<CompressedNode<K, V>>(occupiedIndices, std::move(newKeyValuePairs));
                }
                // Found key/value pair with a matching key. If values match
                // then avoid doing anything otherwise copy and update.
                if (std::any_cast<K>(keyOrNull.value()) == std::any_cast<K>(key)) {
                    auto newKeyValuePairs = keyValuePairs;
                    newKeyValuePairs[2 * index + 1] = value;
                    return std::make_shared<CompressedNode<K, V>>(occupiedIndices, std::move(newKeyValuePairs));
                }
                // Two different keys at the same index, resolve collision.
                auto newNode = ResolveCollision(bitIndex + TrieNode<K, V>::hashBitsPerLevel, keyOrNull.value(), valueOrNode, key, keyHash, value);
                auto newKeyValuePairs = keyValuePairs;
                newKeyValuePairs[2 * index] = std::nullopt;
                newKeyValuePairs[2 * index + 1] = newNode;
                return std::make_shared<CompressedNode<K, V>>(occupiedIndices, std::move(newKeyValuePairs));

            } else {
                // Adding new key/value mapping.
                int occupiedCount = __builtin_popcount(occupiedIndices);
                if (occupiedCount >= 16) {
                    // Too many occupied: inflate compressed node into full node and
                    // update descendant at the corresponding index.
                    auto fullNode = Inflate(bitIndex);
                    int trieIdx = TrieNode<K, V>::TrieIndex(keyHash, bitIndex);
                    fullNode->descendants_[trieIdx] = std::make_shared<CompressedNode<K, V>>(0, emptyArray)
                        ->Put(bitIndex + TrieNode<K, V>::hashBitsPerLevel, key, keyHash, value);
                    return fullNode;
                } else {
                    // Grow keyValuePairs by inserting key/value pair at the given
                    // index.
                    std::vector<std::optional<std::any>> newKeyValuePairs;
                    newKeyValuePairs.reserve(2 * (occupiedCount + 1));

                    int prefixLength = 2 * index;
                    newKeyValuePairs.insert(newKeyValuePairs.end(), keyValuePairs.begin(), keyValuePairs.begin() + prefixLength);

                    newKeyValuePairs.push_back(key);
                    newKeyValuePairs.push_back(value);

                    newKeyValuePairs.insert(newKeyValuePairs.end(), keyValuePairs.begin() + prefixLength, keyValuePairs.end());
                    return std::make_shared<CompressedNode<K, V>>(occupiedIndices | bit, std::move(newKeyValuePairs));
                }
            }
        }

        std::optional<std::any> Get(int bitIndex, const std::any& key, int keyHash) const override {
            int bit = 1 << TrieNode<K, V>::TrieIndex(keyHash, bitIndex);
            if ((occupiedIndices & bit) == 0) {
                return std::nullopt;
            }

            const int index = CompressedIndex(bit);
            auto keyOrNull = keyValuePairs[2 * index];
            auto valueOrNode = keyValuePairs[2 * index + 1];
            if (!keyOrNull.has_value()) {
                if (!valueOrNode.has_value()) {
                    return std::nullopt;
                }
                auto node = std::any_cast<std::shared_ptr<TrieNode<K, V>>>(valueOrNode.value());
                return node->Get(bitIndex + TrieNode<K, V>::hashBitsPerLevel, key, keyHash);
            }

            if (std::any_cast<K>(keyOrNull.value()) == std::any_cast<K>(key)) {
                return valueOrNode;
            }

            return std::nullopt;
        }
    };


    template <typename K, typename V>
    class PersistentHashMap {
    public:
        std::shared_ptr<TrieNode<K, V>> root_;

        PersistentHashMap() : root_(nullptr) {}

        PersistentHashMap(std::shared_ptr<TrieNode<K, V>> root) : root_(root) {}

        static std::shared_ptr<PersistentHashMap<K, V>> Empty() {
            return std::make_shared<PersistentHashMap<K, V>>();
        }

        PersistentHashMap Put(const K& key, const V& value) {
            auto newRoot = (root_ ? root_ : std::make_shared<CompressedNode<K, V>>())->Put(0, key, std::hash<K>{}(key), value);
            if (newRoot == root_) {
                return *this;
            }
            return PersistentHashMap<K,V>(newRoot);
        }

        std::optional<V> operator[](const K& key) const {
            if (!root_) {
                return std::nullopt;
            }

            auto v = root_->Get(0, key, std::hash<K>{}(key));
            if (!v.has_value()) {
                return std::nullopt;
            }
            std::make_optional(std::any_cast<V>(v.value()));
            return std::make_optional(std::any_cast<V>(v.value()));
        }
    };

    // TrieNode
    template <typename K, typename V>
    const int TrieNode<K, V>::hashBitsPerLevel = 5;

    template <typename K, typename V>
    const int TrieNode<K, V>::hashBitsPerLevelMask = (1 << hashBitsPerLevel) - 1;

    // FullNode
    template <typename K, typename V>
    const int FullNode<K, V>::numElements = 1 << TrieNode<K, V>::hashBitsPerLevel;

    template <typename K, typename V>
    const std::vector<std::optional<std::any>>& CompressedNode<K, V>::emptyArray = {};

} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_PERSISTENT_HASH_MAP_H_