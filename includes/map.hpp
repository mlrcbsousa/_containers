#ifndef MAP_HPP
#define MAP_HPP

#include "compares.hpp"
#include "red_black_tree.hpp"
#include "pair.hpp"
#include <stdexcept>

namespace ft
{
	template <typename Key, typename T, typename Compare = std::less<Key>, typename Allocator = std::allocator<pair<const Key, T> > >
	class	map
	{
		public:
			class	value_compare;

			typedef Key									key_type;
			typedef T									mapped_type;
			typedef pair<const key_type, mapped_type>	value_type;
			typedef std::size_t							size_type;
			typedef std::ptrdiff_t						difference_type;
			typedef Compare								key_compare;
			typedef Allocator							allocator_type;

		protected:
			typedef RedBlackTree<value_type, value_compare, allocator_type>	RedBlackTree;

		public:
			typedef value_type&										reference;
			typedef const value_type&								const_reference;
			typedef typename Allocator::pointer						pointer;
			typedef typename Allocator::const_pointer				const_pointer;
			typedef typename RedBlackTree::iterator					iterator;
			typedef typename RedBlackTree::const_iterator			const_iterator;
			typedef typename RedBlackTree::reverse_iterator			reverse_iterator;
			typedef typename RedBlackTree::const_reverse_iterator	const_reverse_iterator;

			class	value_compare
			{
				public:
					value_compare(const key_compare& comp = key_compare()) : _comparator(comp) {}
					bool	operator()(const value_type& lhs, const value_type& rhs) const
					{
						return (_comparator(lhs.first, rhs.first));
					}

				protected:
					key_compare	_comparator;
			};

			explicit map(const key_compare &comp = key_compare(), const allocator_type& allocator = allocator_type()) : _rbt(value_compare(comp), allocator), _comp(comp)
			{
			}

			template <typename InputIt>
			map(InputIt first, InputIt last, const key_compare& comp = key_compare(), const allocator_type& alloc = allocator_type()) : _rbt(value_compare(comp), alloc), _comp(comp)
			{
				insert(first, last);
			}

			map(const map& other)
			{
				*this = other;
			}

			~map(void)
			{
			}

			map& operator=(const map& other)
			{
				this->_rbt = other._rbt;

				return (*this);
			}

			allocator_type	get_allocator(void) const
			{
				return (this->_rbt.allocator);
			}

			pair<iterator, bool> insert(const value_type& value)
			{
				node* current = this->_rbt.search(value);

				if (current == NULL)
				{
					this->_rbt.insert(value);
					return (pair<iterator, bool>(iterator(this->_rbt.search(value)), true));
				}
				return (pair<iterator, bool>(iterator(current), false));
			}

			iterator	insert(iterator hint, const value_type& value)
			{
				node* current = this->_rbt.search(value);

				if (current == NULL)
				{
					this->_rbt.insert(value);
					(void)hint; // The RedBlackTree always insert as close as possible (at the end of the tree)
					return (iterator(this->_rbt.search(value)));
				}
				return (iterator(current));
			}

			template <typename InputIt>
			void	insert(InputIt first, InputIt last)
			{
				for (InputIt it = first; it != last; it++)
				{
					this->insert(*it);
				}
			}

			iterator find(const Key& key)
			{
				return (iterator(this->_rbt.search(value_type(key, mapped_type()))));
			}

			const_iterator find(const Key& key) const
			{
				return (const_iterator(find(key)));
			}

			void	clear(void)
			{
				this->_rbt.clear();
			}

			bool	empty(void) const
			{
				if (size() == 0)
					return (true);
				return (false);
			}

			size_type	size(void) const
			{
				return (this->_rbt.size());
			}

			size_type	max_size(void) const
			{
				return (this->_rbt.allocator.max_size());
			}

			T&	at(const Key& key)
			{
				node* element = this->_rbt.search(value_type(key, mapped_type()));

				if (element != NULL)
				{
					return (element->data->second);
				}

				throw std::out_of_range("map::at:  key not found");
			}

			const T&	at(const Key& key) const
			{
				return (at(key));
			}

			T&	operator[](const Key& key)
			{
				pair<Key, mapped_type>	dflt = value_type(key, mapped_type());

				node*	element = this->_rbt.search(dflt);

				if (element != NULL)
				{
					return (element->data->second);
				}

				this->_rbt.insert(dflt);
				return (this->_rbt.search(dflt)->data->second);
			}

			void	erase(iterator pos)
			{
				node* toRemove = pos.node();
				this->_rbt.remove(toRemove);
			}

			void	erase(iterator first, iterator last)
			{
				while (first != last)
				{
					erase(first++);
				}
			}

			size_type	erase(const Key& key)
			{
				node*	toRemove = this->_rbt.search(value_type(key, mapped_type()));

				if (toRemove != NULL)
				{
					this->_rbt.remove(toRemove);
					return (1);
				}
				return (0);
			}

			void	swap(map& other)
			{
				node*			tempRoot = this->_rbt._root;
				allocator_type	tempAlloc = this->_rbt.allocator;
				value_compare	tempComp = this->_rbt._compare;

				this->_rbt._root = other._rbt._root;
				this->_rbt.allocator = other._rbt.allocator;
				this->_rbt._compare = other._rbt._compare;

				other._rbt._root = tempRoot;
				other._rbt.allocator = tempAlloc;
				other._rbt._compare = tempComp;
			}

			size_type	count(const Key& key) const
			{
				if (this->_rbt.search(value_type(key, mapped_type())) != NULL)
				{
					return (1);
				}
				return (0);
			}

			iterator	begin(void)
			{
				return (iterator(this->_rbt.min()));
			}

			const_iterator	begin(void) const
			{
				return (const_iterator(this->_rbt.min()));
			}

			reverse_iterator	rbegin(void)
			{
				return (reverse_iterator(this->_rbt.max()));
			}

			const_reverse_iterator	rbegin(void) const
			{
				return (const_reverse_iterator(this->_rbt.max()));
			}

			iterator	end(void)
			{
				return (iterator(NULL));
			}

			const_iterator	end(void) const
			{
				return (const_iterator(NULL));
			}

			reverse_iterator	rend(void)
			{
				return (reverse_iterator(NULL));
			}

			const_reverse_iterator	rend(void) const
			{
				return (const_reverse_iterator(NULL));
			}

			iterator	lower_bound(const Key& key)
			{
				node*	current = this->_rbt._root;
				node*	rtrn = NULL;

				while (current != NULL)
				{
					if (_comp(current->data->first, key))
					{
						current = current->right;
					}
					else
					{
						rtrn = current;
						current = current->left;
					}
				}

				return (iterator(rtrn));
			}

			const_iterator	lower_bound(const Key& key) const
			{
				return (const_iterator(lower_bound(key)));
			}

			iterator	upper_bound(const Key& key)
			{
				node*	rtrn = lower_bound(key).node();

				if (rtrn && !_comp(key, rtrn->data->first)) // If there's a node GREATER THAN or EQUAL to 'key' and it's not GREATER THAN. (Basically, if its equal)
				{
					return (RedBlackTree::findSuccessor(rtrn));
				}

				return (iterator(rtrn));
			}

			const_iterator	upper_bound(const Key& key) const
			{
				return (const_iterator(upper_bound(key)));
			}

			pair<iterator, iterator>	equal_range(const Key& key)
			{
				return (pair<iterator, iterator>(lower_bound(key), upper_bound(key)));
			}

			pair<const_iterator, const_iterator>	equal_range(const Key& key) const
			{
				return (pair<const_iterator, const_iterator>(lower_bound(key), upper_bound(key)));
			}

			key_compare	key_comp() const
			{
				return (_comp);
			}

			value_compare	value_comp() const
			{
				return (_comp);
			}

		private:
			typedef typename RedBlackTree::node node;
			RedBlackTree	_rbt;
			key_compare		_comp;
	};

	template <typename Key, typename T, typename Compare, typename Allocator>
	bool	operator==(const ft::map<Key, T, Compare, Allocator>& lhs, const ft::map<Key, T, Compare, Allocator>& rhs)
	{
		return (lhs.size() == rhs.size() && ft::equal(lhs.begin(), lhs.end(), rhs.begin()));
	}

	template <typename Key, typename T, typename Compare, typename Allocator>
	bool	operator!=(const ft::map<Key, T, Compare, Allocator>& lhs, const ft::map<Key, T, Compare, Allocator>& rhs)
	{
		return (!(lhs == rhs));
	}

	template <typename Key, typename T, typename Compare, typename Allocator>
	bool	operator<(const ft::map<Key, T, Compare, Allocator>& lhs, const ft::map<Key, T, Compare, Allocator>& rhs)
	{
		return (ft::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end()));
	}

	template <typename Key, typename T, typename Compare, typename Allocator>
	bool	operator<=(const ft::map<Key, T, Compare, Allocator>& lhs, const ft::map<Key, T, Compare, Allocator>& rhs)
	{
		return (lhs < rhs || lhs == rhs);
	}

	template <typename Key, typename T, typename Compare, typename Allocator>
	bool	operator>(const ft::map<Key, T, Compare, Allocator>& lhs, const ft::map<Key, T, Compare, Allocator>& rhs)
	{
		return (!(lhs < rhs) && !(lhs == rhs));
	}

	template <typename Key, typename T, typename Compare, typename Allocator>
	bool	operator>=(const ft::map<Key, T, Compare, Allocator>& lhs, const ft::map<Key, T, Compare, Allocator>& rhs)
	{
		return (!(lhs < rhs));
	}

	template <typename Key, typename T, typename Compare, typename Allocator>
	void	swap(ft::map<Key, T, Compare, Allocator>& lhs, ft::map<Key, T, Compare, Allocator>& rhs)
	{
		lhs.swap(rhs);
	}
}

#endif
