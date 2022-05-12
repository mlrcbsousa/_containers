#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <memory>
#include "compares.hpp"
#include "iterator.hpp"
#include "enable_if.hpp"
#include "is_integral.hpp"

#include <iostream> // Remove

namespace ft
{
	template <typename T, typename Allocator = std::allocator<T> >
	class	vector
	{
		public:
			// Member types
			typedef T											value_type;
			typedef Allocator									allocator_type;
			typedef std::size_t									size_type;
			typedef std::ptrdiff_t								difference_type;
			typedef value_type&									reference;
			typedef const value_type&							const_reference;
			typedef typename Allocator::pointer					pointer;
			typedef typename Allocator::const_pointer			const_pointer;
			typedef random_access_iterator<value_type>			iterator;
			typedef random_access_iterator<const value_type>	const_iterator;
			typedef reverse_iterator<const_iterator>			const_reverse_iterator;
			typedef reverse_iterator<iterator>					reverse_iterator;

			// The default constructor is implicit on the next constructor.
			// vector(void)
			// {
			// }

			explicit vector(const allocator_type& alloc = allocator_type()) : _size(0), _capacity(0), _allocator(alloc)
			{
				this->c = NULL;
			}

			explicit vector(size_type n, const value_type& val = value_type(), const allocator_type& alloc = allocator_type()) : _size(0), _capacity(0), _allocator(alloc)
			{
				this->c = NULL;

				if (n <= 0)
				{
					return;
				}

				_increaseCapacity(false, n, false);

				for (size_type i = 0; i < n; i++)
				{
					this->c[i] = val;
					this->_size++;
				}
			}

			template <typename InputIterator>
			vector(typename ft::enable_if<!ft::is_integral<InputIterator>::value, InputIterator>::type first, InputIterator last, const allocator_type& alloc = allocator_type()) : _size(0), _capacity(0), _allocator(alloc)
			{
				this->c = NULL;

				if (last - first <= 0)
				{
					return;
				}

				_increaseCapacity(false, last - first, false);

				for (InputIterator it = first; it < last; it++)
				{
					this->c[this->_size] = *it;
					this->_size++;
				}
			}

			vector(const vector& other) : _size(0), _capacity(0), _allocator(other._allocator)
			{
				this->c = NULL;

				if (other.end() - other.begin() <= 0)
				{
					return;
				}

				_increaseCapacity(false, other.end() - other.begin(), false);

				for (const_iterator it = other.begin(); it < other.end(); it++)
				{
					this->c[this->_size] = *it;
					this->_size++;
				}
			}

			~vector(void)
			{
				this->_allocator.deallocate(this->c, this->_capacity);
			}

			iterator	begin(void)
			{
				return (iterator(this->c));
			}

			const_iterator	begin(void) const
			{
				return (const_iterator(this->c));
			}

			iterator	end(void)
			{
				return (iterator(this->c + this->_size));
			}

			const_iterator	end(void) const
			{
				return (const_iterator(this->c + this->_size));
			}

			reverse_iterator	rbegin(void)
			{
				return (reverse_iterator(end()));
			}

			const_reverse_iterator	rbegin(void) const
			{
				return (const_reverse_iterator(end()));
			}

			reverse_iterator	rend(void)
			{
				return (reverse_iterator(begin()));
			}

			const_reverse_iterator	rend(void) const
			{
				return (const_reverse_iterator(begin()));
			}

			template<typename InputIt>
			void	assign(typename ft::enable_if<!ft::is_integral<InputIt>::value, InputIt>::type first, InputIt last)
			{
				if (last - first <= 0)
				{
					return;
				}

				_increaseCapacity(false, last - first, false);

				for (InputIt it = first; it < last; it++)
				{
					this->c[this->_size] = *it;
					this->_size++;
				}
			}

			void	assign(size_type count, const T& value)
			{
				if (count > this->_capacity)
				{
					_increaseCapacity(false, count, false);
				}

				for (size_type i = 0; i < count; i++)
				{
					this->c[i] = value;
				}

				this->_size = count;
			}

			void	push_back(const T& value)
			{
				if (this->_size == this->_capacity)
				{
					_increaseCapacity(true, this->_capacity * 2);
				}

				this->c[this->_size] = value;

				this->_size++;
			}

			void	pop_back(void)
			{
				this->_size--;
			}

			void	clear(void)
			{
				erase(begin(), end());
			}

			vector&	operator=(const vector& other)
			{
				if (other._size > this->_capacity)
				{
					_increaseCapacity(false, other._size, false);
				}

				for (std::size_t i = 0; i < other._size; i++)
				{
					this->c[i] = other[i];
				}

				this->_size = other._size;

				return (*this);
			}

			size_type	size(void) const
			{
				return (this->_size);
			}

			size_type	capacity(void) const
			{
				return (this->_capacity);
			}

			bool	empty(void) const
			{
				return (this->_size == 0);
			}

			reference	at(size_type pos)
			{
				if (pos >= this->_size)
				{
					throw std::out_of_range("vector");
				}

				return (this->c[pos]);
			}

			const_reference	at(size_type pos) const
			{
				return (at(pos));
			}

			reference	operator[](size_type pos)
			{
				return (this->c[pos]);
			}

			const_reference	operator[](size_type pos) const
			{
				return (this->c[pos]);
			}

			allocator_type get_allocator(void) const
			{
				return (this->_allocator);
			}

			void	reserve(size_type new_cap)
			{
				if (new_cap > this->_capacity)
				{
					_increaseCapacity(this->_size > 0, new_cap, false);
				}
			}

			size_type	max_size(void) const
			{
				return (this->_allocator.max_size());
			}

			T*	data(void)
			{
				return (this->c); // Check if <vector> returns NULL on MacOS
			}

			const T*	data(void) const
			{
				return (this->c); // Check if <vector> returns NULL on MacOS
			}

			reference	front(void)
			{
				return (this->c[0]);
			}

			const_reference	front(void) const
			{
				return (this->c[0]);
			}

			reference	back(void)
			{
				return (this->c[this->_size - 1]);
			}

			const_reference	back(void) const
			{
				return (this->c[this->_size - 1]);
			}

			void	swap(vector& other)
			{
				T* temp_c = this->c;
				size_type temp_size = this->_size;
				size_type temp_capacity = this->_capacity;
				allocator_type temp_allocator = this->_allocator;

				this->c = other.c;
				this->_size = other._size;
				this->_capacity = other._capacity;
				this->_allocator = other._allocator;

				other.c = temp_c;
				other._size = temp_size;
				other._capacity = temp_capacity;
				other._allocator = temp_allocator;
			}

			iterator	insert(iterator pos, const T& value)
			{
				// size_type posIndex = pos - begin();

				// if (this->_capacity - this->_size <= 0)
				// {
				// 	_increaseCapacity(true, this->_capacity + 1, false);
				// }

				// for (size_type i = this->_size - 1; i >= posIndex; i--)
				// {
				// 	this->c[i + 1] = this->c[i];

				// 	if (i == 0) // We need to manually verify if (i == 0) because since it's an unsigned integer, if we decrement it when its value is 0, it will become a huge number (therefore, bigger than posIndex and it'll continue to loop)
				// 	{
				// 		break;
				// 	}
				// }

				// this->c[posIndex] = value;

				// this->_size++;

				insert(pos, size_type(1), value);
				return (pos);
			}

			void	insert(iterator pos, size_type count, const T& value)
			{
				size_type posIndex = pos - begin();

				if (count > this->_capacity - this->_size)
				{
					_increaseCapacity(true, this->_size + count);
				}

				for (size_type i = this->_size - 1; i >= posIndex; i--)
				{
					this->c[i + count] = this->c[i];

					if (i == 0) // We need to manually verify if (i == 0) because since it's an unsigned integer, if we decrement it when its value is 0, it will become a huge number (therefore, bigger than posIndex and it'll continue to loop)
					{
						break;
					}
				}

				for (size_type i = 0; i < count; i++)
				{
					this->c[posIndex + i] = value;
				}

				this->_size += count;
			}

			template <typename InputIt>
			void	insert(iterator pos, typename ft::enable_if<!ft::is_integral<InputIt>::value, InputIt>::type first, InputIt last)
			{
				size_type posIndex = pos - begin();
				size_type count = last - first;

				if (count > this->_capacity - this->_size)
				{
					_increaseCapacity(true, this->_size + count);
				}

				for (size_type i = this->_size - 1; i > posIndex; i--)
				{
					this->c[i + count] = this->c[i];
				}

				if (posIndex == 0 && count > 0)
				{
					this->c[count] = this->c[0];
				}

				for (size_type i = 0; i < count; i++)
				{
					this->c[posIndex + i] = *(first + i);
				}
				this->_size += count;
			}

			void	resize(size_type count, T value = T())
			{
				if (count > this->_capacity)
				{
					_increaseCapacity(this->_size > 0, count, false);
				}

				for (size_type i = this->_size; i < count; i++)
				{
					this->c[i] = value;
				}
				this->_size = count;
			}

			iterator	erase(iterator pos)
			{
				size_type posIndex = pos - begin();

				for (size_type i = posIndex; i < this->_size; i++)
				{
					this->c[i] = this->c[i + 1];
				}
				this->_size--;

				return (pos);
			}

			iterator	erase(iterator first, iterator last)
			{
				size_type posIndex = first - begin();
				size_type count = last - first;
				bool rtrn_end = (last == end());

				for (size_type i = posIndex; i < this->_size - count; i++)
				{
					this->c[i] = this->c[i + count];
				}
				this->_size -= count;

				if (rtrn_end)
				{
					return (end());
				}
				else if (count == 0)
				{
					return (last);
				}
				return (last - count);
			}

		protected:
			T*	c;

		private:
			// Variables
			size_type	_size;
			size_type	_capacity;
			allocator_type	_allocator;

			// Functions
			void	_increaseCapacity(bool copyValues, size_type capacity, bool doubleCapacity = true)
			{
				size_type newCapacity;

				if (doubleCapacity)
				{
					newCapacity = (this->_capacity == 0 ? 1 : this->_capacity);

					while (newCapacity < capacity)
					{
						newCapacity *= 2;
					}
				}
				else
				{
					newCapacity = capacity;
				}

				if (copyValues)
				{
					T* newContainer = this->_allocator.allocate(newCapacity);

					for (size_type i = 0; i < this->_size; i++)
					{
						newContainer[i] = this->c[i];
					}

					if (this->c)
					{
						this->_allocator.deallocate(this->c, this->_capacity);
					}

					this->c = newContainer;
				}
				else
				{
					if (this->c)
					{
						this->_allocator.deallocate(this->c, this->_capacity);
					}

					this->c = this->_allocator.allocate(newCapacity);

					this->_size = 0;
				}

				this->_capacity = newCapacity;
			}
	};

	template <typename U, typename Alloc>
	bool	operator==(const ft::vector<U, Alloc>& lhs, const ft::vector<U, Alloc>& rhs)
	{
		if (lhs.size() == rhs.size())
		{
			return (ft::equal(lhs.begin(), lhs.end(), rhs.begin()));
		}

		return (false);
	}

	template <typename U, typename Alloc>
	bool	operator!=(const ft::vector<U, Alloc>& lhs, const ft::vector<U, Alloc>& rhs)
	{
		return (!(lhs == rhs));
	}

	template <typename U, typename Alloc>
	bool	operator<(const ft::vector<U, Alloc>& lhs, const ft::vector<U, Alloc>& rhs)
	{
		return (ft::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end()));
	}

	template <typename U, typename Alloc>
	bool	operator<=(const ft::vector<U, Alloc>& lhs, const ft::vector<U, Alloc>& rhs)
	{
		return (!(rhs < lhs));
	}

	template <typename U, typename Alloc>
	bool	operator>(const ft::vector<U, Alloc>& lhs, const ft::vector<U, Alloc>& rhs)
	{
		return (rhs < lhs);
	}

	template <typename U, typename Alloc>
	bool	operator>=(const ft::vector<U, Alloc>& lhs, const ft::vector<U, Alloc>& rhs)
	{
		return (!(lhs < rhs));
	}

	template <class T, class Alloc>
	void	swap(ft::vector<T, Alloc> &lhs, ft::vector<T, Alloc> &rhs)
	{
		lhs.swap(rhs);
	}

}

#endif
