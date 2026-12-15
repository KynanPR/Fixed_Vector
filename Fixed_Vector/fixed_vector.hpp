#pragma once
#include <vector>
#include <algorithm> // for std::copy_n and std::fill


template <class T, size_t kMaxSize>
class fixed_vector
{
public:
	// Member types

	// https://en.cppreference.com/w/cpp/language/type_alias
	using value_type = T;
	using size_type = size_t;
	using pointer = T*;
	using const_pointer = T const*;
	using reference = T&;
	using const_reference = T const&;

	using iterator = typename std::vector<value_type>::iterator;
	using const_iterator = typename std::vector<value_type>::const_iterator;



	// Member functions

	fixed_vector() : m_data{}, m_current_size{} { m_data.reserve(kMaxSize); }

	fixed_vector(size_type count, const_reference value) : m_data{}, m_current_size{ count }
	{
		m_data.reserve(kMaxSize);
		// set elements {0} --> {count} = {value}

		for (size_t i = 0; i < count; ++i) {
			m_data.emplace_back(value);
		}
		// what if they're trying to fill it with above kMaxSize values?
	}

	explicit fixed_vector(size_type count) : m_data{}, m_current_size{ count }
	{
		m_data.reserve(kMaxSize);
		for (size_t i = 0; i < count; ++i) {
			m_data.emplace_back();
		}
		// what if they're trying to fill it with above kMaxSize values?
	}

	fixed_vector(fixed_vector const& other) : fixed_vector() { *this = other; }

	fixed_vector& operator= (fixed_vector const& other)
	{
		resize(other.m_current_size);
		for (size_t i = 0; i < other.m_current_size; ++i) {
			m_data[i] = other.m_data[i];
		}
		return *this;
	}


	// Element access

	reference operator [] (size_type pos) { return m_data[pos]; }
	const_reference operator [] (size_type pos) const { return m_data[pos]; }

	reference front() { return m_data.front(); }
	const_reference front() const { return m_data.front(); }

	reference back() { return m_data[m_current_size - 1]; }
	const_reference back() const { return m_data[m_current_size - 1]; }


	// Iterators

	iterator begin() {
		return m_data.begin();
	}

	const_iterator begin() const {
		return m_data.cbegin();
	}

	iterator end() {
		return std::next(m_data.begin(), size());
	}
	const_iterator end() const {
		return std::next(m_data.cbegin(), size());
	}


	// Capacity

	bool empty() const { return m_current_size == 0; }

	size_type size() const { return m_current_size; }

	size_type max_size() const { return kMaxSize; }


	// Modifiers

	void clear() {
		/* clear all elements, remember the number of available elements is controlled by {m_current_size} */
		m_data.clear();
		m_current_size = 0;
	}

	iterator erase(iterator pos)
	{
		m_current_size -= 1;
		return m_data.erase(pos);
	}

	void push_back(const_reference value)
	{
		// Throws exception if vector already contains {kMaxSize} elements
		if (m_current_size == kMaxSize) {
			throw "No space";
		}
		m_data.push_back(value);
		m_current_size += 1;
	}

	void pop_back()
	{
		// If there is no elements to remove the behaviour is undefined
		// decrement {m_current_size}
		m_data.pop_back();
		m_current_size -= 1;
	}

	void resize(size_type count)
	{
		// Throws exception if invalid size
		if (count > kMaxSize) {
			throw "Bad size";
		}
		// set {m_current_size} to {count}
		m_data.resize(count);
		m_current_size = count;
	}


private:
	std::vector<value_type> m_data; // the data
	size_type m_current_size;     // the number of elements currently in the vector
	// gives the index of the last element + 1
};