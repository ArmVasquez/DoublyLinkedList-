#pragma once

template <typename T>
class DoublyLinkedList {
private: 
	// Node class
	class Node {
	public:
		T data;
		Node* next;
		Node* previous;

		Node(T data);
	};

	Node *head;

public:
	// Iterator class
	class Iterator {
	public:
		Iterator(Node* ptr);
		Iterator& operator++();
		Iterator operator++(int);
		bool operator!=(const Iterator& other) const;
		bool operator==(const Iterator& other) const;
		T& operator*() const;
		T* operator->() const;

	private:
		Node* current;
	};

	Iterator begin() const;
	Iterator end() const;

	// Constructors and destructors
	DoublyLinkedList();
	~DoublyLinkedList();

	// Disabling copy constructor and assignment operator
	DoublyLinkedList(const DoublyLinkedList& other) = delete;
	DoublyLinkedList& operator=(const DoublyLinkedList& other) = delete;

	// Methods
	bool insertAtStart(T data);
	bool insertAtEnd(T data);
	bool insertAtPosition(T data, unsigned int position);
	
	bool deleteElement(unsigned int position);
	bool deleteFromStart();
	bool deleteFromEnd();
	bool deleteList();

	Node* find(T data);
	void printList();
};

#include "DoublyLinkedList.tpp"
