#ifndef ITERATOR_HPP
#define ITERATOR_HPP

#include "iterator_traits.hpp"

namespace ft
{
	template <typename T>
	class	random_access_iterator
	{
		public:
			typedef T								value_type;
			typedef value_type&						reference;
			typedef const value_type&				const_reference;
			typedef value_type*						pointer;
			typedef const value_type*				const_pointer;
			typedef std::ptrdiff_t					difference_type;
			typedef std::random_access_iterator_tag	iterator_category;

			random_access_iterator(void)
			{
				this->_ptr = NULL;
			}

			random_access_iterator(const random_access_iterator& other)
			{
				*this = other;
			}

			random_access_iterator(pointer ptr)
			{
				this->_ptr = ptr;
			}

			~random_access_iterator(void)
			{
			}

			random_access_iterator& operator=(const random_access_iterator& rhs)
			{
				this->_ptr = rhs._ptr;
				return (*this);
			}

			operator random_access_iterator<const value_type>(void) const
			{
				return (this->_ptr);
			}

			bool operator==(const random_access_iterator& rhs)
			{
				return (this->_ptr == rhs._ptr);
			}

			bool operator!=(const random_access_iterator& rhs)
			{
				return (this->_ptr != rhs._ptr);
			}

			bool operator<(const random_access_iterator& rhs)
			{
				return (this->_ptr < rhs._ptr);
			}

			bool operator>(const random_access_iterator& rhs)
			{
				return (this->_ptr > rhs._ptr);
			}

			bool operator<=(const random_access_iterator& rhs)
			{
				return (this->_ptr <= rhs._ptr);
			}

			bool operator>=(const random_access_iterator& rhs)
			{
				return (this->_ptr >= rhs._ptr);
			}

			reference operator*(void) const
			{
				return (*this->_ptr);
			}

			pointer operator->(void) const
			{
				return (this->_ptr);
			}

			random_access_iterator& operator++(void)
			{
				this->_ptr++;
				return (*this);
			}

			random_access_iterator	operator++(int)
			{
				random_access_iterator old = *this;
				operator++();
				return (old);
			}

			random_access_iterator& operator--(void)
			{
				this->_ptr--;
				return (*this);
			}

			random_access_iterator	operator--(int)
			{
				random_access_iterator old = *this;
				operator--();
				return (old);
			}

			random_access_iterator operator+(difference_type n) const
			{
				return (random_access_iterator(this->_ptr + n));
			}

			random_access_iterator operator+(const random_access_iterator& rhs) const
			{
				return (random_acess_iterator(this->_ptr + rhs._ptr));
			}

			random_access_iterator operator-(difference_type n) const
			{
				return (random_access_iterator(this->_ptr - n));
			}

			difference_type operator-(const random_access_iterator& rhs) const
			{
				return (this->_ptr - rhs._ptr);
			}

			random_access_iterator& operator+=(difference_type n)
			{
				this->_ptr += n;
				return (*this);
			}

			random_access_iterator&	operator-=(difference_type n)
			{
				this->_ptr -= n;
				return (*this);
			}

			reference operator[](difference_type n) const
			{
				return (this->_ptr[n]);
			}

		private:
			pointer _ptr;
	};

	template <typename Iterator>
	class	reverse_iterator
	{
		public:
			typedef Iterator													iterator_type;
			typedef typename std::iterator_traits<Iterator>::iterator_category	iterator_category;
			typedef typename std::iterator_traits<Iterator>::value_type			value_type;
			typedef typename std::iterator_traits<Iterator>::difference_type	difference_type;
			typedef typename std::iterator_traits<Iterator>::pointer			pointer;
			typedef typename std::iterator_traits<Iterator>::reference			reference;

			reverse_iterator(void)
			{
				this->current = new Iterator();
			}

			explicit reverse_iterator(iterator_type x)
			{
				this->current = x;
			}

			template <typename U>
			reverse_iterator(const reverse_iterator<U>& other)
			{
				this->current = other.current;
			}

			template <typename U>
			reverse_iterator&	operator=(const reverse_iterator<U>& other)
			{
				this->current = other.current;

				return (*this);
			}

			iterator_type	base(void) const
			{
				return (this->current);
			}

			reference	operator*(void) const
			{
				Iterator tmp = this->current;
				--tmp;
				return (*tmp);
			}

			pointer	operator->(void) const
			{
				return (&this->current);
			}

			reference	operator[](difference_type n) const
			{
				return (this->current + n);
			}

			reverse_iterator& operator++(void)
			{
				this->current--;
				return (*this);
			}

			reverse_iterator	operator++(int)
			{
				reverse_iterator old = *this;
				this->current--;
				return (old);
			}

			reverse_iterator& operator--(void)
			{
				this->current++;
				return (*this);
			}

			reverse_iterator	operator--(int)
			{
				reverse_iterator old = *this;
				this->current++;
				return (old);
			}

			reverse_iterator operator+(difference_type n) const
			{
				return (reverse_iterator(this->current - n));
			}

			reverse_iterator operator-(difference_type n) const
			{
				return (reverse_iterator(this->current + n));
			}

			difference_type operator-(const reverse_iterator& rhs) const
			{
				return (this->current + rhs.current);
			}

			reverse_iterator& operator+=(difference_type n)
			{
				this->current -= n;
				return (*this);
			}

			reverse_iterator&	operator-=(difference_type n)
			{
				this->current += n;
				return (*this);
			}

			reverse_iterator& operator=(const reverse_iterator& rhs)
			{
				this->current = rhs.current;
				return (*this);
			}

			bool operator==(const reverse_iterator& rhs)
			{
				return (this->current == rhs.current);
			}

			bool operator!=(const reverse_iterator& rhs)
			{
				return (this->current != rhs.current);
			}

			bool operator<(const reverse_iterator& rhs)
			{
				return (this->current < rhs.current);
			}

			bool operator>(const reverse_iterator& rhs)
			{
				return (this->current > rhs.current);
			}

			bool operator<=(const reverse_iterator& rhs)
			{
				return (this->current <= rhs.current);
			}

			bool operator>=(const reverse_iterator& rhs)
			{
				return (this->current >= rhs.current);
			}

		protected:
			iterator_type	current;
	};
}

#endif
