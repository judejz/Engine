#ifndef FLUTTER_LIB_BASE_ORDERED_MAP_H
#define FLUTTER_LIB_BASE_ORDERED_MAP_H

#include <functional>
namespace keels {

template <typename Key, typename Value>
class OrderedMap {
public:

    void insert(const Key& key, const Value& value) {
        auto it = data_.find(key);
        if (it != data_.end()) {
            it->second = value;
        } else {
            data_[key] = value;
            keys_.push_back(key);
        }
    }

    bool erase(const Key& key) {
        auto it = data_.find(key);
        if (it != data_.end()) {
            data_.erase(it);
            keys_.erase(std::remove(keys_.begin(), keys_.end(), key), keys_.end());
            return true;
        }
        return false;
    }

    Value& operator[](const Key& key) {
        if (data_.find(key) == data_.end()) {
            keys_.push_back(key);
        }
        return data_[key];
    }

    std::vector<std::pair<Key&, Value&>> items() {
        std::vector<std::pair<Key&, Value&>> items;
        for (auto& key : keys_) {
            items.emplace_back(key, data_.at(key));
        }
        return items;
    }

    bool hasKey(const Key& key) const {
        if (!data_.empty()) {
            auto tmp = data_.begin()->first;
        }
        return data_.find(key) != data_.end();
    }

    bool empty() const {
        return data_.empty();
    }

    size_t size() const {
        return data_.size();
    }

private:
    std::vector<Key> keys_{}; // sorted by insertion order
    std::map<Key, Value> data_{};  // unordered map for fast access
};



} // namespace keels
#endif // FLUTTER_LIB_BASE_ORDERED_MAP_H