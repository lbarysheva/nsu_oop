#include "BitArray.h"
#include <algorithm>
#include <climits>
#include <stdexcept>

namespace {
    const int WORD_BITS = sizeof(unsigned long) * 8;
}

BitArray::BitArray() : size_(0) {}

BitArray::~BitArray() = default;

BitArray::BitArray(const BitArray& b) : data_(b.data_), size_(b.size_) {}

int BitArray::words_for(int bits){
    return bits / WORD_BITS + (bits % WORD_BITS != 0 ? 1 : 0);
}

void BitArray::clear_tail(){
    int used = size_ % WORD_BITS;
    if (used != 0) {
        data_.back() &= (1UL << used) - 1;
    }
}

void BitArray::check_index(int i) const{
    if (i < 0 || i >= size_) {
        throw std::out_of_range("BitArray index out of range");
    }
}

BitArray::BitArray(int num_bits, unsigned long value) : BitArray() {
    if (num_bits < 0) {
        throw std::invalid_argument("BitArray negative size");
    }
    data_.resize(words_for(num_bits), 0UL);
    size_ = num_bits;
    if (num_bits > 0) {
        data_[0] = value;
        clear_tail();
    }
}

void BitArray::resize(int num_bits, bool value) {
    if (num_bits < 0) {
        throw std::invalid_argument("BitArray negative size");
    }
    data_.resize(words_for(num_bits), 0UL);
    int old_size = size_;
    size_ = num_bits;
    for (int i = old_size; i < num_bits; ++i) {
        set(i, value);
    }
    clear_tail();
}

void BitArray::clear(){
    data_.clear();
    size_ = 0;
}

bool BitArray::empty() const{
    return size_ == 0;
}

bool BitArray::any() const{
    for (int i = 0; i < words_for(size_); ++i) {
        if (data_[i] != 0) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const{
    return !any();
}

BitArray& BitArray::set(int n, bool val) {
    check_index(n);
    unsigned long mask = 1UL << (n % WORD_BITS);
    if (val) {
        data_[n / WORD_BITS] |= mask;
    }
    else {
        data_[n / WORD_BITS] &= ~mask;
    }
    return *this;
}

BitArray& BitArray::set() {
    std::fill(data_.begin(), data_.end(), ~0UL);
    clear_tail();
    return *this;
}

BitArray& BitArray::reset(int n) {
    return set(n, false);
}

BitArray& BitArray::reset(){
    std::fill(data_.begin(), data_.end(), 0UL);
    return *this;
}

void BitArray::push_back(bool bit){
    if (size_ == INT_MAX) {
        throw std::length_error("BitArray: too large");
    }
    if (size_ % WORD_BITS == 0) {
        data_.push_back(0UL);
    }
    ++size_;
    set(size_ - 1, bit);
}

void BitArray::swap(BitArray& b){
    data_.swap(b.data_);
    std::swap(size_, b.size_);
}

BitArray BitArray::operator<<(int n) const{
    BitArray result(*this);
    result <<= n;
    return result;
}

BitArray BitArray::operator>>(int n) const{
    BitArray result(*this);
    result >>= n;
    return result;
}

int BitArray::count() const{
    int total = 0;
    for (int i = 0; i < size_; ++i) {
        if ((*this)[i]) {
            ++total;
        }
    }
    return total;
}

int BitArray::size() const{
    return size_;
}

bool BitArray::operator[](int i) const{
    check_index(i);
    return (data_[i / WORD_BITS] >> (i % WORD_BITS)) & 1UL;
}

bool operator==(const BitArray& a, const BitArray& b){
    if (a.size() != b.size()) {
        return false;
    }
    for (int i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

BitArray BitArray::operator~() const{
    BitArray result(*this);
    for (int i = 0; i < words_for(size_); ++i) {
        result.data_[i] = ~result.data_[i];
    }
    result.clear_tail();
    return result;
}

BitArray operator^(const BitArray& b1, const BitArray& b2){
    BitArray result(b1);
    result ^= b2;
    return result;
}

BitArray operator&(const BitArray& b1, const BitArray& b2){
    BitArray result(b1);
    result &= b2;
    return result;
}

bool operator!=(const BitArray& a, const BitArray& b){
    return !(a == b);
}

BitArray operator|(const BitArray& b1, const BitArray& b2){
    BitArray result(b1);
    result |= b2;
    return result;
}

void BitArray::check_same_size(const BitArray& b) const{
    if (size_ != b.size_) {
        throw std::invalid_argument("BitArray: sizes differ");
    }
}

BitArray& BitArray::operator=(const BitArray& b){
    BitArray copy(b);
    swap(copy);
    return *this;
}

std::string BitArray::to_string() const{
    std::string text;
    for (int i = size_ - 1; i >= 0; --i) {
        if ((*this)[i]){
            text += '1';
        }
        else{
            text += '0';
        }
    }
    return text;
}

BitArray& BitArray::operator&=(const BitArray& b){
    check_same_size(b);
    for (int i = 0; i < words_for(size_); ++i) {
        data_[i] &= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b){
    check_same_size(b);
    for (int i = 0; i < words_for(size_); ++i) {
        data_[i] |= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b){
    check_same_size(b);
    for (int i = 0; i < words_for(size_); ++i) {
        data_[i] ^= b.data_[i];
    }
    return *this;
}

BitArray& BitArray::operator<<=(int n){
    if (n < 0) {
        throw std::invalid_argument("BitArray negative shift");
    }
    for (int i = size_ - 1; i >= 0; --i) {
        set(i, i >= n && (*this)[i - n]);
    }
    return *this;
}

BitArray& BitArray::operator>>=(int n){
    if (n < 0) {
        throw std::invalid_argument("BitArray negative shift");
    }
    for (int i = 0; i < size_; ++i) {
        set(i, n < size_ - i && (*this)[i + n]);
    }
    return *this;
}

BitArray::reference::reference(BitArray& bitarray, int index) : bitarray_(bitarray), index_(index) {}

BitArray::reference& BitArray::reference::operator=(bool x){
    bitarray_.set(index_, x);
    return *this;
}

BitArray::reference& BitArray::reference::operator=(const reference& x){
    bool value = x;
    bitarray_.set(index_, value);
    return *this;
}

BitArray::reference::operator bool() const{
    const BitArray& constArray = bitarray_;
    return constArray[index_];
}

BitArray::reference BitArray::operator[](int i){
    check_index(i);
    return reference(*this, i);
}
