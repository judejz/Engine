#include "persistent_hash_map.h"

namespace keels {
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

    template class TrieNode<std::string, int>;
    template class TrieNode<int, int>;
    template class FullNode<std::string, int>;
    template class FullNode<int, int>;
    template class CompressedNode<std::string, int>;
    template class CompressedNode<int, int>;
} // namespace keels