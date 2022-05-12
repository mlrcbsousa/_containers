#ifndef RED_BLACK_TREE_HPP
#define RED_BLACK_TREE_HPP

#include <iostream>
#include <sstream>

#define BLACK 0
#define RED 1

namespace ft
{
	template <typename T, typename Compare = std::less<T>, typename Allocator = std::allocator<T> >
	class	RedBlackTree
	{
		private:
			template <bool condition, typename T1, typename T2>
			struct	SelectType;

		protected:
			template <typename U>
			struct Node
			{
				T*	data;
				unsigned int	color : 1;
				Node<T>	*left, *parent, *right;

				Node(T* data)
				{
					this->data = data;
					this->color = RED;
					this->left = this->right = this->parent = NULL;
				}
			};

			template <typename U, bool constant>
			class	RBTiterator
			{
				public:
					typedef T													value_type;
					typedef typename SelectType<constant, T const &, T &>::type	reference; // Tks dcavalei for the tip
					typedef typename SelectType<constant, T const *, T *>::type	pointer;
					typedef std::ptrdiff_t										difference_type;
					typedef std::random_access_iterator_tag						iterator_category;

					RBTiterator(void)
					{
						this->_ptr = NULL;
					}

					RBTiterator(const RBTiterator& other)
					{
						*this = other;
					}

					RBTiterator(Node<U>* ptr)
					{
						this->_ptr = ptr;
					}

					~RBTiterator(void)
					{
					}

					RBTiterator& operator=(const RBTiterator& rhs)
					{
						this->_ptr = rhs._ptr;
						return (*this);
					}

					operator RBTiterator<value_type, true>(void) const
					{
						return (this->_ptr);
					}

					bool operator==(const RBTiterator& rhs)
					{
						return (this->_ptr == rhs._ptr);
					}

					bool operator!=(const RBTiterator& rhs)
					{
						return (this->_ptr != rhs._ptr);
					}

					reference operator*(void) const
					{
						return (*this->_ptr->data);
					}

					pointer operator->(void) const
					{
						return (this->_ptr->data);
					}

					RBTiterator& operator++(void)
					{
						this->_ptr = RedBlackTree::findSuccessor(this->_ptr);
						return (*this);
					}

					RBTiterator	operator++(int)
					{
						RBTiterator old = *this;
						operator++();
						return (old);
					}

					RBTiterator& operator--(void)
					{
						this->_ptr = RedBlackTree::findPredecessor(this->_ptr);
						return (*this);
					}

					RBTiterator	operator--(int)
					{
						RBTiterator old = *this;
						operator--();
						return (old);
					}

					Node<U>*	node(void) const
					{
						return (this->_ptr);
					}

				private:
					Node<U>* _ptr;
			};

			template <typename Iterator>
			class	RBTreverseIterator
			{
				public:
					typedef Iterator													iterator_type;
					typedef typename std::iterator_traits<Iterator>::iterator_category	iterator_category;
					typedef typename std::iterator_traits<Iterator>::value_type			value_type;
					typedef typename std::iterator_traits<Iterator>::difference_type	difference_type;
					typedef typename std::iterator_traits<Iterator>::pointer			pointer;
					typedef typename std::iterator_traits<Iterator>::reference			reference;

					RBTreverseIterator(void) : current(iterator_type())
					{
					}

					explicit RBTreverseIterator(iterator_type x)
					{
						this->current = x;
					}

					template <typename U>
					RBTreverseIterator(const RBTreverseIterator<U>& other)
					{
						this->current = other.current;
					}

					iterator_type	base(void) const
					{
						return (this->current);
					}

					reference	operator*(void) const
					{
						return (*(this->current));
					}

					pointer	operator->(void) const
					{
						return (&(operator*()));
					}

					RBTreverseIterator& operator++(void)
					{
						--this->current;
						return (*this);
					}

					RBTreverseIterator	operator++(int)
					{
						RBTreverseIterator old = *this;
						operator++();
						return (old);
					}

					RBTreverseIterator& operator--(void)
					{
						++this->current;
						return (*this);
					}

					RBTreverseIterator	operator--(int)
					{
						RBTreverseIterator old = *this;
						operator--();
						return (old);
					}

					bool operator==(const RBTreverseIterator& rhs)
					{
						return (this->current == rhs.current);
					}

					bool operator!=(const RBTreverseIterator& rhs)
					{
						return (this->current != rhs.current);
					}

				protected:
					iterator_type	current;
			};

		public:
			typedef std::size_t							size_type;
			typedef RBTiterator<T, false>				iterator;
			typedef RBTiterator<T, true>				const_iterator;
			typedef RBTreverseIterator<iterator>		reverse_iterator;
			typedef RBTreverseIterator<const_iterator>	const_reverse_iterator;
			typedef Node<T>								node;
			typedef typename Allocator::template rebind<Node<T> >::other	node_allocator;

			Allocator		allocator;
			node_allocator	nodeAllocator;
			Node<T>*		_root;
			Compare			_compare;

			explicit RedBlackTree(const Compare& compare = Compare(), const Allocator& alloc = Allocator())
			{
				allocator = alloc;
				_compare = compare;
				this->_root = NULL;
			}

			RedBlackTree(const RedBlackTree& other)
			{
				*this = other;
			}

			~RedBlackTree(void)
			{
				_freeMemory(this->_root);
			}

			RedBlackTree&	operator=(const RedBlackTree& other)
			{
				_freeMemory(this->_root);

				Node<T>* last = other.max(other._root);

				for (Node<T>* current = other.min(other._root); current != last; current = findSuccessor(current))
				{
					insert(*(current->data));
				}

				if (last != NULL)
				{
					insert(*(last->data));
				}

				return (*this);
			}

			void	insert(const T& data)
			{
				T* newData = this->allocator.allocate(1);
				this->allocator.construct(newData, data);

				Node<T>* newNode = nodeAllocator.allocate(1);
				nodeAllocator.construct(newNode, newData);

				if (this->_root == NULL)
				{
					this->_root = newNode;
					newNode->color = 0;
					return;
				}

				Node<T>*	currentNode = this->_root;

				findNewHome:
					if (!this->_compare(data, *(currentNode->data))) // Greater than or equals
					{
						if (currentNode->right != NULL)
						{
							currentNode = currentNode->right;
							goto findNewHome;
						}
						else
						{
							newNode->parent = currentNode;
							currentNode->right = newNode;
						}
					}
					else if (this->_compare(data, *(currentNode->data))) // Smaller than
					{
						if (currentNode->left != NULL)
						{
							currentNode = currentNode->left;
							goto findNewHome;
						}
						else
						{
							newNode->parent = currentNode;
							currentNode->left = newNode;
						}
					}

				_fixTree(newNode);
			}

			void	remove(const T& data)
			{
				Node<T>* node = search(this->_root, data);

				remove(node);
			}

			void	remove(Node<T>*& node)
			{
				if (this->_root == NULL || node == NULL)
				{
					return;
				}

				_bstRemove(node);

				if (node != NULL && node->color == BLACK)
				{
					_fixRemove(node);
				}
			}

			Node<T>*	search(const T& data) const
			{
				return (search(this->_root, data));
			}

			Node<T>*	search(Node<T>* root, const T& data) const
			{
				if (root == NULL)
				{
					return (NULL);
				}

				Node<T>*	currentNode = root;

				findNode:
					if (!this->_compare(*(currentNode->data), data) && !this->_compare(data, *(currentNode->data))) // Equals (Neither smaller nor bigger): (!a < b && !b < a))
					{
						return (currentNode);
					}
					else if (this->_compare(*(currentNode->data), data) && currentNode->right != NULL) // Greater than
					{
						currentNode = currentNode->right;
						goto findNode;
					}
					else if (this->_compare(data, *(currentNode->data)) && currentNode->left != NULL) // Less than
					{
						currentNode = currentNode->left;
						goto findNode;
					}

				return (NULL);
			}

			void	clear(void)
			{
				_freeMemory(this->_root);
				this->_root = NULL;
			}

			size_type	size(void) const
			{
				return (_countNodes(this->_root));
			}

			bool	verifyIntegrity(void)
			{
				if (this->_root == NULL)
				{
					return (true);
				}

				return (
					this->_root->color == BLACK &&
					_verifyParents(this->_root) &&
					// _verifyBlackHeight(this->_root) &&
					_verifyRedness(this->_root) &&
					_verifyValues(this->_root)
				);
			}

			std::string	dump(bool colors = true)
			{
				return (_dump("", this->_root, false, colors));
			}

			void	print(bool colors = true)
			{
				std::string	tree = dump(colors);

				if (tree.length() > 0)
				{
					std::cout << tree;
				}
				else
				{
					std::cout << "<empty tree>" << std::endl;
				}
			}

			static Node<T>*	findPredecessor(Node<T>* node)
			{
				if (node != NULL)
				{
					if (node->left != NULL)
					{
						node = node->left;
						while (node->right != NULL)
						{
							node = node->right;
						}

						return (node);
					}
					else if (node->parent != NULL)
					{
						Node<T>* temp = node;

						if (node->parent->left == node)
						{
							while (temp->parent != NULL && temp->parent->left == temp)
							{
								temp = temp->parent;
							}
						}

						return (temp->parent);
					}
				}

				return (NULL);
			}

			static Node<T>*	findSuccessor(Node<T>* node)
			{
				if (node != NULL)
				{
					if (node->right != NULL)
					{
						node = node->right;
						while (node->left != NULL)
						{
							node = node->left;
						}

						return (node);
					}
					else if (node->parent != NULL)
					{
						Node<T>* temp = node;

						if (node->parent->right == node)
						{
							while (temp->parent != NULL && temp->parent->right == temp)
							{
								temp = temp->parent;
							}
						}

						return (temp->parent);
					}
				}

				return (NULL);
			}

			Node<T>*	min(void) const
			{
				return (min(this->_root));
			}

			Node<T>*	min(Node<T>* root) const
			{
				if (root == NULL)
				{
					return (NULL);
				}

				while (root->left != NULL)
				{
					root = root->left;
				}

				return (root);
			}

			Node<T>*	max(void) const
			{
				return (max(this->_root));
			}

			Node<T>*	max(Node<T>* root) const
			{
				if (root == NULL)
				{
					return (NULL);
				}

				while (root->right != NULL)
				{
					root = root->right;
				}

				return (root);
			}

		private:
			void	_fixTree(Node<T>* newNode)
			{
				if (newNode == NULL || newNode->parent == NULL || newNode->parent->color == BLACK)
				{
					return;
				}

				Node<T>*	uncleNode = _findUncle(newNode);
				if (uncleNode == NULL || uncleNode->color == BLACK)
				{
					if (_isLR(newNode))
					{
						_LRtoLL(newNode);
						_rotateLL(newNode);
					}
					else if (_isRL(newNode))
					{
						_RLtoRR(newNode);
						_rotateRR(newNode);
					}
					else if (_isLL(newNode))
					{
						_rotateLL(newNode);
					}
					else if (_isRR(newNode))
					{
						_rotateRR(newNode);
					}
					else
					{
						return;
					}

					_fixTree(newNode);
				}
				else if (uncleNode->color == RED)
				{
					newNode->parent->color = BLACK;
					uncleNode->color = BLACK;

					if (newNode->parent->parent->parent != NULL) // If parent->parent not root
					{
						newNode->parent->parent->color = RED;
						_fixTree(newNode->parent->parent);
					}
				}
			}

			Node<T>*	_findUncle(const Node<T>* nephew)
			{
				if (nephew != NULL && nephew->parent != NULL && nephew->parent->parent != NULL)
				{
					if (nephew->parent->parent->left != nephew->parent)
					{
						return (nephew->parent->parent->left);
					}
					else if (nephew->parent->parent->right != nephew->parent)
					{
						return (nephew->parent->parent->right);
					}
				}

				return (NULL);
			}

			bool	_isLR(const Node<T>* node)
			{
				if (node != NULL && node->parent != NULL && node->parent->parent != NULL)
				{
					return (node->parent->right == node && node->parent->parent->left == node->parent);
				}

				return (false);
			}

			bool	_isRL(const Node<T>* node)
			{
				if (node != NULL && node->parent != NULL && node->parent->parent != NULL)
				{
					return (node->parent->left == node && node->parent->parent->right == node->parent);
				}

				return (false);
			}

			bool	_isLL(const Node<T>* node)
			{
				if (node != NULL && node->parent != NULL && node->parent->parent != NULL)
				{
					return (node->parent->left == node && node->parent->parent->left == node->parent);
				}

				return (false);
			}

			bool	_isRR(const Node<T>* node)
			{
				if (node != NULL && node->parent != NULL && node->parent->parent != NULL)
				{
					return (node->parent->right == node && node->parent->parent->right == node->parent);
				}

				return (false);
			}

			void	_RLtoRR(Node<T>*& node)
			{
				Node<T>*	root = node->parent->parent;
				Node<T>*	newMiddle = node;
				Node<T>*	temp = newMiddle->right;

				newMiddle->parent = root;
				newMiddle->right = root->right;
				newMiddle->right->parent = newMiddle;
				root->right = newMiddle;
				if (temp != NULL)
				{
					temp->parent = root->right->right;
				}
				root->right->right->left = temp;

				node = root->right->right;
			}

			void	_LRtoLL(Node<T>*& node)
			{
				Node<T>*	root = node->parent->parent;
				Node<T>*	newMiddle = node;
				Node<T>*	temp = newMiddle->left;

				newMiddle->parent = root;
				newMiddle->left = root->left;
				newMiddle->left->parent = newMiddle;
				root->left = newMiddle;
				if (temp != NULL)
				{
					temp->parent = root->left->left;
				}
				root->left->left->right = temp;

				node = root->left->left;
			}

			void	_rotateRR(Node<T>*& node)
			{
				if (node == NULL || node->parent == NULL || node->parent->parent == NULL)
				{
					return;
				}

				Node<T>*	root = node->parent->parent;
				Node<T>*	newRoot = root->right;
				Node<T>*	temp = newRoot->left;

				if (root->parent != NULL)
				{
					_updateParent(root, newRoot);
				}

				newRoot->parent = root->parent;
				newRoot->left = root;

				root->parent = newRoot;
				if (temp != NULL)
				{
					temp->parent = root;
				}
				root->right = temp;

				// Colors
				newRoot->color = BLACK;
				newRoot->left->color = RED;

				if (newRoot->parent == NULL)
				{
					this->_root = newRoot;
				}
			}

			void	_rotateLL(Node<T>*& node)
			{
				if (node == NULL || node->parent == NULL || node->parent->parent == NULL)
				{
					return;
				}

				Node<T>*	root = node->parent->parent;
				Node<T>*	newRoot = root->left;
				Node<T>*	temp = newRoot->right;

				if (root->parent != NULL)
				{
					_updateParent(root, newRoot);
				}

				newRoot->parent = root->parent;
				newRoot->right = root;

				root->parent = newRoot;
				if (temp != NULL)
				{
					temp->parent = root;
				}
				root->left = temp;

				// Colors
				newRoot->color = BLACK;
				newRoot->right->color = RED;

				if (newRoot->parent == NULL)
				{
					this->_root = newRoot;
				}
			}

			void	_freeMemory(Node<T>*& node)
			{
				if (node == NULL)
				{
					return;
				}

				_freeMemory(node->left);
				_freeMemory(node->right);

				_free(node);
			}

			size_type	_countNodes(Node<T>* node) const
			{
				if (node == NULL)
				{
					return (0);
				}

				size_type size = 1; // Current node
				size += _countNodes(node->left);
				size += _countNodes(node->right);

				return (size);
			}

			bool	_verifyParents(Node<T>* root)
			{
				if (root != NULL)
				{
					Node<T>* currentNode = root;

					if ((currentNode->left != NULL && currentNode->left->parent != currentNode) ||
						(currentNode->right != NULL && currentNode->right->parent != currentNode))
					{
						return (false);
					}

					if (!_verifyParents(currentNode->left) || !_verifyParents(currentNode->right))
					{
						return (false);
					}
				}

				return (true);
			}

			bool	_verifyBlackHeight(Node<T>* root)
			{
				return (_getBlackHeight(root) > 1);
			}

			size_type	_getBlackHeight(Node<T>* root)
			{
				if (root == NULL)
				{
					return (1);
				}

				size_type leftBlackHeight = _getBlackHeight(root->left);
				size_type rightBlackHeight = _getBlackHeight(root->right);

				if (leftBlackHeight != rightBlackHeight || leftBlackHeight == 0)
				{
					return (0);
				}
				else
				{
					return (leftBlackHeight + (root->color == BLACK ? 1 : 0));
				}
			}

			bool	_verifyRedness(Node<T>* root)
			{
				if (root != NULL)
				{
					if (root->color == RED)
					{
						if (root->parent != NULL && root->parent->color == RED)
						{
							return (false);
						}
					}
					else
					{
						return (_verifyRedness(root->left) && _verifyRedness(root->right));
					}
				}

				return (true);
			}

			bool	_verifyValues(Node<T>* root)
			{
				if (root != NULL)
				{
					if ((root->left != NULL && this->_compare(*(root->data), *(root->left->data))) || (root->right != NULL && this->_compare(*(root->right->data), *(root->data))))
					{
						return (false);
					}

					return (_verifyValues(root->left) && _verifyValues(root->right));
				}

				return (true);
			}

			void	_updateParent(Node<T>* node, Node<T>* replaceNode)
			{
				if (node == NULL || node->parent == NULL)
				{
					return;
				}

				if (node->parent->left == node)
				{
					node->parent->left = replaceNode;
				}
				else if (node->parent->right == node)
				{
					node->parent->right = replaceNode;
				}
			}

			void	_bstRemove(Node<T>*& node)
			{
				if (node->left == NULL && node->right == NULL) // 0 childs
				{
					_updateParent(node, NULL);
					if (this->_root == node)
					{
						this->_root = NULL;
					}

					_free(node);
					node = NULL;
				}
				else if (node->left != NULL && node->right != NULL) // 2 childs
				{
					Node<T>* predecessor = findPredecessor(node);

					T* temp = node->data;
					node->data = predecessor->data;
					predecessor->data = temp;

					_bstRemove(predecessor);
					node = predecessor;
				}
				else // 1 child
				{
					Node<T>* childNode = node->left;

					if (node->right != NULL)
					{
						childNode = node->right;
					}

					_updateParent(node, childNode);
					childNode->parent = node->parent;
					if (this->_root == node)
					{
						this->_root = childNode;
					}

					_free(node);
					node = childNode;
				}
			}

			void	_fixRemove(Node<T>* node)
			{
				if (node == NULL || node->parent == NULL)
				{
					return;
				}

				while (node != this->_root && node->color == BLACK)
				{
					if (node->parent->left == node)
					{
						_fixRemoveLeftChild(node);
					}
					else if (node->parent->right == node)
					{
						_fixRemoveRightChild(node);
					}
				}
				node->color = BLACK;
			}

			void	_fixRemoveLeftChild(Node<T>*& node)
			{
				if (node->parent != NULL && node->parent->right != NULL)
				{
					Node<T>* sibling = node->parent->right;

					if (sibling->color == RED) // Case 3.1
					{
						sibling->color = BLACK;
						node->parent->color = RED;

						_rotateRR(node->parent);
						sibling = node->parent->right;
					}

					if ((sibling->left == NULL || sibling->left->color == BLACK) && (sibling->right == NULL || sibling->right->color == BLACK)) // Case 3.2
					{
						sibling->color = RED;

						node = node->parent;
					}
					else
					{
						if (sibling->right == NULL || sibling->right->color == BLACK) // Case 3.3
						{
							sibling->left->color = BLACK;
							sibling->color = RED;

							_rotateLL(sibling);
							sibling = node->parent->right;
						}

						// Case 3.4
						sibling->color = node->parent->color;
						node->parent->color = BLACK;
						sibling->right->color = BLACK;

						_rotateRR(node->parent);
						node = this->_root;
					}
				}
			}

			void	_fixRemoveRightChild(Node<T>*& node)
			{
				if (node->parent != NULL && node->parent->left != NULL)
				{
					Node<T>* sibling = node->parent->left;

					if (sibling->color == RED) // Case 3.1
					{
						sibling->color = BLACK;
						node->parent->color = RED;

						_rotateLL(node->parent);
						sibling = node->parent->left;
					}

					if ((sibling->right == NULL || sibling->right->color == BLACK) && (sibling->left == NULL || sibling->left->color == BLACK)) // Case 3.2
					{
						sibling->color = RED;

						node = node->parent;
					}
					else
					{
						if (sibling->left == NULL || sibling->left->color == BLACK) // Case 3.3
						{
							sibling->right->color = BLACK;
							sibling->color = RED;

							_rotateRR(sibling);
							sibling = node->parent->left;
						}

						// Case 3.4
						sibling->color = node->parent->color;
						node->parent->color = BLACK;
						sibling->left->color = BLACK;

						_rotateLL(node->parent);
						node = this->_root;
					}
				}
			}

			std::string	_dump(const std::string& prefix, const Node<T>* node, bool isLeft, bool colors)
			{
				if (node == NULL)
				{
					return ("");
				}

				std::stringstream stream;

				std::string	red, black, white, reset = "";

				if (colors == true)
				{
					red = "\033[0;31m";
					black = "\033[1;30m";
					white = "\033[0;97m";
					reset = "\033[0m";
				}

				stream << white << prefix;

				stream << (isLeft ? "├──" : "└──") << reset;

				stream << (node->color == BLACK ? black : red) << " " << node->data->second << reset << std::endl;

				stream << _dump(prefix + (isLeft ? "│   " : "    "), node->left, true, colors);
				stream << _dump(prefix + (isLeft ? "│   " : "    "), node->right, false, colors);

				return (stream.str());
			}

			void	_free(Node<T>*& node)
			{
				if (node == NULL)
				{
					return;
				}

				this->allocator.destroy(node->data);
				this->allocator.deallocate(node->data, 1);

				node->data = NULL;

				nodeAllocator.destroy(node);
				nodeAllocator.deallocate(node, 1);

				node = NULL;
			}

			template <typename IfTrue, typename IfFalse>
			struct	SelectType<true, IfTrue, IfFalse>
			{
				typedef IfTrue	type;
			};

			template <typename IfTrue, typename IfFalse>
			struct	SelectType<false, IfTrue, IfFalse>
			{
				typedef IfFalse	type;
			};
	};
}

#endif
