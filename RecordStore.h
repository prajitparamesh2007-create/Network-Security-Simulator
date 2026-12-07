#ifndef RECORDSTORE_H
#define RECORDSTORE_H
#include <vector>
#include <algorithm>
#include <utility>
template<class T> class RecordStore {
    std::vector<T> records;
public:
    void add(T value) { records.push_back(std::move(value)); }
    const std::vector<T>& all() const { return records; }
    void swap(RecordStore& other) { records.swap(other.records); }
};
template<class Range, class Predicate>
auto findRecord(const Range& range, Predicate predicate) {
    return std::find_if(range.begin(), range.end(), predicate);
}
#endif
