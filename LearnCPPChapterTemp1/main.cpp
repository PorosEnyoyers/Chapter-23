#include <iostream>
#include <memory>
#include <cassert>
#include <initializer_list>
#include <algorithm>

template<typename T>
class Array
{
private:
	int m_length{};
	std::unique_ptr<T[]> m_arr{};

public:
	//constructor
	Array(int length) :
		m_length{ length }
	{
		assert(length > 0 && "Invalid array size!!!");
		m_arr = std::make_unique<T[]>(length);
	}

	//List constructor
	Array(std::initializer_list<T> list) noexcept
		: m_length { static_cast<int>(list.size()) }
	{
		assert(m_length > 0 && "Invalid array size!!!");
		m_arr = std::make_unique<T[]>(m_length);
		std::copy(list.begin(), list.end(), m_arr.get());
	}

	//list assignment
	Array& operator=(std::initializer_list<T> list)
	{
		int length = static_cast<int>(list.size());
		if (m_length != length)
		{
			m_length = length;
			m_arr.reset();
			m_arr = std::make_unique<T[]>(length);
		}
		std::copy(list.begin(), list.end(), m_arr.get());
		return *this;
	}

	//copy constructor
	Array(const Array& arr) :
		m_length{ arr.getLength() }
	{
		if (m_length > 0)
		{
			m_arr = std::make_unique<T[]>(m_length);
			std::copy_n(arr.m_arr.get(), m_length, m_arr.get());
		}
	}

	//copy assignment
	Array& operator=(const Array& arr)
	{
		if (&arr == this)
			return *this;

		reallocate(arr.getLength());
		std::copy_n(arr.m_arr.get(), m_length, m_arr.get());

		return *this;
	}

	//move constructor
	Array(Array&& arr) noexcept
		: m_length{ arr.getLength() }, m_arr{ std::move(arr.m_arr) }
	{
		arr.m_length = 0;
	}

	//move assignment
	Array& operator=(Array&& arr) noexcept
	{
		if (&arr == this)
			return *this;

		erase();

		m_length = arr.m_length;
		m_arr = std::move(arr.m_arr);
		arr.erase();

		return *this;
	}

	void reallocate(int newLength)
	{
		erase();

		if (newLength <= 0)
			return;

		m_arr = std::make_unique<T[]>(newLength);
		m_length = newLength;
	}

	int getLength() const { return m_length; }

	void erase() { m_arr.reset(); m_length = 0; }

	T& operator[](int index)
	{
		assert(index >= 0 && index < m_length);
		return m_arr[index];
	}

	void resize(int newLength)
	{
		if (newLength == m_length)
			return;

		if (newLength <= 0)
		{
			erase();
			return;
		}

		std::unique_ptr<T[]> arr{std::make_unique<T[]>(newLength)};

		if (m_length > 0)
		{
			int elementsToCopy{ (newLength > m_length) ? m_length : newLength };
			std::copy_n(m_arr.get(), elementsToCopy, arr.get());
		}

		m_arr.reset();
		m_arr = std::move(arr);
		m_length = newLength;
	}

	void insertBefore(T value, int index)
	{
		assert(index >= 0 && index <= m_length);

		std::unique_ptr<T[]> arr{std::make_unique<T[]>(m_length + 1)};

		std::copy_n(m_arr.get(), index, arr.get());

		arr[index] = value;

		std::copy_n(m_arr.get() + index, m_length - index, arr.get() + index + 1);

		m_arr.reset();
		m_arr = std::move(arr);
		++m_length;
	}

	void remove(int index)
	{
		assert(index >= 0 && index < m_length);

		if (m_length == 1)
		{
			erase();
			return;
		}

		std::unique_ptr<T[]> arr{std::make_unique<T[]>(m_length - 1)};

		std::copy_n(m_arr.get(), index, arr.get());

		std::copy_n(m_arr.get() + index + 1, m_length - index - 1, arr.get() + index);

		m_arr.reset();
		m_arr = std::move(arr);
		--m_length;
	}

	void insertAtBeginning(T value) { insertBefore(value, 0); }
	void insertAtEnd(T value) { insertBefore(value, m_length); }
};

int main()
{
	// Declare an array with 10 elements
	Array<int> array{ 1,2,3,4,5,6,7,8,8,190 };

	array = { 1,2,3,4,5,6,7,8,9,10 };

	// Fill the array with numbers 1 through 10
	for (int i{ 0 }; i < 10; ++i)
		array[i] = i + 1;

	// Resize the array to 8 elements
	array.resize(8);

	// Insert the number 20 before element with index 5
	array.insertBefore(20, 5);

	// Remove the element with index 3
	array.remove(3);

	// Add 30 and 40 to the end and beginning
	array.insertAtEnd(30);
	array.insertAtBeginning(40);

	// A few more tests to ensure copy constructing / assigning arrays
	// doesn't break things
	{
		Array b{ array };
		b = array;
		b = b;
		array = array;
	}

	// Print out all the numbers
	for (int i{ 0 }; i < array.getLength(); ++i)
		std::cout << array[i] << ' ';

	std::cout << '\n';

	return 0;
}