#ifndef FLUTTER_LIB_FOUNDATION_OBSERVER_LIST_H_
#define FLUTTER_LIB_FOUNDATION_OBSERVER_LIST_H_

#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <list>
#include <iterator>

namespace keels {
    template <typename T>
    class ObserverList {
    public:
        void add(const T& item) {
            isDirty_ = true;
            list_.push_back(item);
        }

        bool remove(const T& item) {
            isDirty_ = true;
            set_.clear();
            auto it = std::find(list_.begin(), list_.end(), item);
            if (it != list_.end()) {
                list_.erase(it);
                return true;
            }
            return false;
        }

        void clear() {
            isDirty_ = false;
            list_.clear();
            set_.clear();
        }

        bool contains(const T& element) {
            if (list_.size() < 3) {
                return std::find(list_.begin(), list_.end(), element) != list_.end();
            }
            if (isDirty_) {
                for (const auto& item : list_) {
                    set_.insert(item);
                }
                isDirty_ = false;
            }
            return set_.find(element) != set_.end();
        }

        typename std::vector<T>::iterator begin() {
            return list_.begin();
        }

        typename std::vector<T>::iterator end() {
            return list_.end();
        }

        bool isEmpty() {
            return list_.empty();
        }

        bool isNotEmpty() {
            return !list_.empty();
        }

        std::vector<T> toList() {
            return list_;
        }

    private:

        std::vector<T> list_ = {};

        bool isDirty_ = false;

        std::unordered_set<T> set_;
    };

    template <typename T>
    class HashedObserverList {
    public:
        void add(const T& item) {
            if (map_.count(item) > 0) {
                map_[item]++;
            } else {
                map_[item] = 1;
                order_.push_back(item);
            }
        }

        bool remove(const T& item) {
            auto it = map_.find(item);
            if (it != map_.end()) {
                if (it->second == 1) {
                    map_.erase(it);
                    order_.remove(item);
                } else {
                    --it->second;
                }
                return true;
            }
            return false;
        }

        bool contains(const T& item) {
            return map_.find(item) != map_.end();
        }

        typename std::list<T>::iterator begin() {
            return order_.begin();
        }

        typename std::list<T>::iterator end() {
            return order_.end();
        }

         bool isEmpty() {
            return map_.empty();
         }

         bool isNotEmpty() {
            return !map_.empty();
         }
    private:
        std::unordered_map<T, int> map_;

        std::list<T> order_;
    };
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_OBSERVER_LIST_H_