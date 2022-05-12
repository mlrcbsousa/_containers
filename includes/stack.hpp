#ifndef STACK_HPP
#define STACK_HPP

#include "vector.hpp"

namespace ft
{
	template <typename T, typename Container = ft::vector<T> >
	class	stack
	{
		public:
			typedef Container container_type;
			typedef typename Container::value_type value_type;
			typedef typename Container::size_type size_type;
			typedef typename Container::reference reference;
			typedef typename Container::const_reference const_reference;

			explicit stack(const Container& cont = Container())
			{
				this->c = cont;
			}

			stack(const stack& other)
			{
				this->c = other.c;
			}

			~stack(void)
			{
			}

			stack<T>& operator=(const stack<T>& other)
			{
				c = other.c;

				return (*this);
			}

			// Element access
			T& top(void)
			{
				return (this->c.back());
			}

			// Capacity
			bool empty(void) const
			{
				return (this->c.size() == 0);
			}

			std::size_t size(void) const
			{
				return (this->c.size());
			}

			// Modifiers
			void push(const T& value)
			{
				this->c.push_back(value);
			}

			void pop(void)
			{
				this->c.pop_back();
			}

			// Operators (non-member)
			template <typename U>
			friend bool operator==(const stack<U>& lhs, const stack<U>& rhs);
			template <typename U>
			friend bool operator!=(const stack<U>& lhs, const stack<U>& rhs);
			template <typename U>
			friend bool operator<(const stack<U>& lhs, const stack<U>& rhs);
			template <typename U>
			friend bool operator<=(const stack<U>& lhs, const stack<U>& rhs);
			template <typename U>
			friend bool operator>(const stack<U>& lhs, const stack<U>& rhs);
			template <typename U>
			friend bool operator>=(const stack<U>& lhs, const stack<U>& rhs);

		protected:
			Container c;
	};

	// Operators (non-member)
	template <typename U>
	bool operator==(const stack<U>& lhs, const stack<U>& rhs)
	{
		return (lhs.c == rhs.c);
	}

	template <typename U>
	bool operator!=(const stack<U>& lhs, const stack<U>& rhs)
	{
		return (lhs.c != rhs.c);
	}

	template <typename U>
	bool operator<(const stack<U>& lhs, const stack<U>& rhs)
	{
		return (lhs.c < rhs.c);
	}

	template <typename U>
	bool operator<=(const stack<U>& lhs, const stack<U>& rhs)
	{
		return (lhs.c <= rhs.c);
	}

	template <typename U>
	bool operator>(const stack<U>& lhs, const stack<U>& rhs)
	{
		return (lhs.c > rhs.c);
	}

	template <typename U>
	bool operator>=(const stack<U>& lhs, const stack<U>& rhs)
	{
		return (lhs.c >= rhs.c);
	}
}

#endif
