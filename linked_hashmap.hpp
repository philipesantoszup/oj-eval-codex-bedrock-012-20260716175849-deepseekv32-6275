/**
 * implement a container like std::linked_hashmap
 */
#ifndef SJTU_LINKEDHASHMAP_HPP
#define SJTU_LINKEDHASHMAP_HPP

// only for std::equal_to<T> and std::hash<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {
    /**
     * In linked_hashmap, iteration ordering is differ from map,
     * which is the order in which keys were inserted into the map.
     * You should maintain a doubly-linked list running through all
     * of its entries to keep the correct iteration order.
     *
     * Note that insertion order is not affected if a key is re-inserted
     * into the map.
     */
    
template<
	class Key,
	class T,
	class Hash = std::hash<Key>, 
	class Equal = std::equal_to<Key>
> class linked_hashmap {
private:
	struct Node {
		typename linked_hashmap::value_type data;
		Node* next_hash;
		Node* prev_hash;
		Node* next_order;
		Node* prev_order;
		
		Node(const typename linked_hashmap::value_type& val) 
			: data(val), next_hash(nullptr), prev_hash(nullptr),
			  next_order(nullptr), prev_order(nullptr) {}
	};
	
	Node** table;
	size_t capacity;
	size_t size_;
	double load_factor;
	
	Node* head;
	Node* tail;
	
	Hash hash_func;
	Equal equal_func;
	
	size_t get_index(const Key& key) const {
		return hash_func(key) % capacity;
	}
	
	Node* find_node(const Key& key) const {
		size_t index = get_index(key);
		Node* current = table[index];
		while (current) {
			if (equal_func(current->data.first, key)) {
				return current;
			}
			current = current->next_hash;
		}
		return nullptr;
	}
	
	void ensure_capacity() {
		if (size_ >= capacity * load_factor) {
			size_t new_capacity = capacity * 2;
			Node** new_table = new Node*[new_capacity];
			for (size_t i = 0; i < new_capacity; i++) {
				new_table[i] = nullptr;
			}
			
			// Reinsert all elements into new table
			for (Node* node = head; node; node = node->next_order) {
				size_t new_index = hash_func(node->data.first) % new_capacity;
				node->next_hash = new_table[new_index];
				node->prev_hash = nullptr;
				if (new_table[new_index]) {
					new_table[new_index]->prev_hash = node;
				}
				new_table[new_index] = node;
			}
			
			delete[] table;
			table = new_table;
			capacity = new_capacity;
		}
	}
	
public:
	/**
	 * the internal type of data.
	 * it should have a default constructor, a copy constructor.
	 * You can use sjtu::linked_hashmap as value_type by typedef.
	 */
	typedef pair<const Key, T> value_type;
 
	class const_iterator;
	class iterator {
	private:
		Node* current;
		const linked_hashmap* container;
		
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = typename linked_hashmap::value_type;
		using pointer = value_type*;
		using reference = value_type&;
		using iterator_category = std::output_iterator_tag;


		iterator(Node* node = nullptr, const linked_hashmap* cont = nullptr)
			: current(node), container(cont) {}
			
		iterator(const iterator &other) 
			: current(other.current), container(other.container) {}
			
		iterator operator++(int) {
			iterator temp = *this;
			if (!current) {
				throw invalid_iterator();
			}
			current = current->next_order;
			return temp;
		}
		
		iterator & operator++() {
			if (!current) {
				throw invalid_iterator();
			}
			current = current->next_order;
			return *this;
		}
		
		iterator operator--(int) {
			iterator temp = *this;
			if (!current) {
				// Decrementing from end() goes to last element
				if (container && container->tail) {
					current = container->tail;
				} else {
					throw invalid_iterator();
				}
			} else {
				current = current->prev_order;
				if (!current) {
					// Cannot decrement past begin()
					throw invalid_iterator();
				}
			}
			return temp;
		}
		
		iterator & operator--() {
			if (!current) {
				// Decrementing from end() goes to last element
				if (container && container->tail) {
					current = container->tail;
				} else {
					throw invalid_iterator();
				}
			} else {
				current = current->prev_order;
				if (!current) {
					// Cannot decrement past begin()
					throw invalid_iterator();
				}
			}
			return *this;
		}
		
		value_type & operator*() const {
			if (!current) throw invalid_iterator();
			return current->data;
		}
		
		bool operator==(const iterator &rhs) const {
			return current == rhs.current;
		}
		
		bool operator==(const const_iterator &rhs) const;
		
		bool operator!=(const iterator &rhs) const {
			return current != rhs.current;
		}
		
		bool operator!=(const const_iterator &rhs) const;

		value_type* operator->() const {
			if (!current) throw invalid_iterator();
			return &(current->data);
		}
		
		friend class linked_hashmap;
		friend class const_iterator;
	};
 
	class const_iterator {
	private:
		const Node* current;
		const linked_hashmap* container;
		
	public:
		const_iterator(const Node* node = nullptr, const linked_hashmap* cont = nullptr)
			: current(node), container(cont) {}
			
		const_iterator(const const_iterator &other)
			: current(other.current), container(other.container) {}
			
		const_iterator(const iterator &other)
			: current(other.current), container(other.container) {}
			
		const_iterator operator++(int) {
			const_iterator temp = *this;
			if (!current) {
				throw invalid_iterator();
			}
			current = current->next_order;
			return temp;
		}
		
		const_iterator & operator++() {
			if (!current) {
				throw invalid_iterator();
			}
			current = current->next_order;
			return *this;
		}
		
		const_iterator operator--(int) {
			const_iterator temp = *this;
			if (!current) {
				// Decrementing from end() goes to last element
				if (container && container->tail) {
					current = container->tail;
				} else {
					throw invalid_iterator();
				}
			} else {
				current = current->prev_order;
				if (!current) {
					// Cannot decrement past begin()
					throw invalid_iterator();
				}
			}
			return temp;
		}
		
		const_iterator & operator--() {
			if (!current) {
				// Decrementing from end() goes to last element
				if (container && container->tail) {
					current = container->tail;
				} else {
					throw invalid_iterator();
				}
			} else {
				current = current->prev_order;
				if (!current) {
					// Cannot decrement past begin()
					throw invalid_iterator();
				}
			}
			return *this;
		}
		
		const value_type & operator*() const {
			if (!current) throw invalid_iterator();
			return current->data;
		}
		
		const value_type* operator->() const {
			if (!current) throw invalid_iterator();
			return &(current->data);
		}
		
		bool operator==(const iterator &rhs) const {
			return current == rhs.current;
		}
		
		bool operator==(const const_iterator &rhs) const {
			return current == rhs.current;
		}
		
		bool operator!=(const iterator &rhs) const {
			return current != rhs.current;
		}
		
		bool operator!=(const const_iterator &rhs) const {
			return current != rhs.current;
		}
		
		friend class linked_hashmap;
	};
 
	linked_hashmap() 
		: capacity(8), size_(0), load_factor(0.75), head(nullptr), tail(nullptr) {
		table = new Node*[capacity];
		for (size_t i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
	}
	
	linked_hashmap(const linked_hashmap &other) 
		: capacity(other.capacity), size_(0), load_factor(other.load_factor), 
		  head(nullptr), tail(nullptr) {
		table = new Node*[capacity];
		for (size_t i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
		
		// Copy all elements
		for (Node* node = other.head; node; node = node->next_order) {
			insert(node->data);
		}
	}
 
	linked_hashmap & operator=(const linked_hashmap &other) {
		if (this == &other) return *this;
		
		clear();
		delete[] table;
		
		capacity = other.capacity;
		size_ = 0;
		load_factor = other.load_factor;
		head = tail = nullptr;
		
		table = new Node*[capacity];
		for (size_t i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
		
		// Copy all elements
		for (Node* node = other.head; node; node = node->next_order) {
			insert(node->data);
		}
		
		return *this;
	}
 
	~linked_hashmap() {
		clear();
		delete[] table;
	}
 
	T & at(const Key &key) {
		Node* node = find_node(key);
		if (!node) throw index_out_of_bound();
		return node->data.second;
	}
	
	const T & at(const Key &key) const {
		const Node* node = find_node(key);
		if (!node) throw index_out_of_bound();
		return node->data.second;
	}
 
	T & operator[](const Key &key) {
		Node* node = find_node(key);
		if (node) {
			return node->data.second;
		}
		
		// Insert default value
		pair<iterator, bool> result = insert(value_type(key, T()));
		return result.first.current->data.second;
	}
 
	const T & operator[](const Key &key) const {
		return at(key);
	}
 
	iterator begin() {
		return iterator(head, this);
	}
	
	const_iterator cbegin() const {
		return const_iterator(head, this);
	}
 
	iterator end() {
		return iterator(nullptr, this);
	}
	
	const_iterator cend() const {
		return const_iterator(nullptr, this);
	}
 
	bool empty() const {
		return size_ == 0;
	}
 
	size_t size() const {
		return size_;
	}
 
	void clear() {
		Node* current = head;
		while (current) {
			Node* next = current->next_order;
			delete current;
			current = next;
		}
		
		head = tail = nullptr;
		size_ = 0;
		
		for (size_t i = 0; i < capacity; i++) {
			table[i] = nullptr;
		}
	}
 
	pair<iterator, bool> insert(const value_type &value) {
		ensure_capacity();
		
		Node* existing = find_node(value.first);
		if (existing) {
			return pair<iterator, bool>(iterator(existing, this), false);
		}
		
		Node* new_node = new Node(value);
		
		// Insert into hash table
		size_t index = get_index(value.first);
		new_node->next_hash = table[index];
		new_node->prev_hash = nullptr;
		if (table[index]) {
			table[index]->prev_hash = new_node;
		}
		table[index] = new_node;
		
		// Insert into order list (at end)
		if (!head) {
			head = tail = new_node;
		} else {
			new_node->prev_order = tail;
			tail->next_order = new_node;
			tail = new_node;
		}
		
		size_++;
		return pair<iterator, bool>(iterator(new_node, this), true);
	}
 
	void erase(iterator pos) {
		if (pos == end() || pos.container != this) {
			throw invalid_iterator();
		}
		
		Node* node = pos.current;
		if (!node) throw invalid_iterator();
		
		// Remove from hash table
		size_t index = get_index(node->data.first);
		
		if (node->prev_hash) {
			node->prev_hash->next_hash = node->next_hash;
		} else {
			table[index] = node->next_hash;
		}
		
		if (node->next_hash) {
			node->next_hash->prev_hash = node->prev_hash;
		}
		
		// Remove from order list
		if (node->prev_order) {
			node->prev_order->next_order = node->next_order;
		} else {
			head = node->next_order;
		}
		
		if (node->next_order) {
			node->next_order->prev_order = node->prev_order;
		} else {
			tail = node->prev_order;
		}
		
		delete node;
		size_--;
	}
 
	size_t count(const Key &key) const {
		return find_node(key) ? 1 : 0;
	}
 
	iterator find(const Key &key) {
		Node* node = find_node(key);
		return iterator(node, this);
	}
	
	const_iterator find(const Key &key) const {
		const Node* node = find_node(key);
		return const_iterator(node, this);
	}
};

template<class Key, class T, class Hash, class Equal>
bool linked_hashmap<Key, T, Hash, Equal>::iterator::operator==(const const_iterator &rhs) const {
	return current == rhs.current;
}

template<class Key, class T, class Hash, class Equal>
bool linked_hashmap<Key, T, Hash, Equal>::iterator::operator!=(const const_iterator &rhs) const {
	return current != rhs.current;
}

}

#endif
