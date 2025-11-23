#include <iostream>
#include <new>

template <class T>
DoublyLinkedList<T>::Iterator::Iterator(Node* ptr) : current(ptr) {}

template <class T>
typename DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator++() {
    if (current) current = current->next;
    return *this;
}

template <class T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Iterator::operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
}

template <class T>
bool DoublyLinkedList<T>::Iterator::operator!=(const Iterator& other) const {
    return current != other.current;
}

template <class T>
bool DoublyLinkedList<T>::Iterator::operator==(const Iterator& other) const {
    return current == other.current;
}

template <class T>
T& DoublyLinkedList<T>::Iterator::operator*() const {
    return current->data;
}

template <class T>
T* DoublyLinkedList<T>::Iterator::operator->() const {
    return &(current->data);
}

template <class T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::begin() const {
    return Iterator(head);
}

template <class T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::end() const {
    return Iterator(nullptr);
}

template <class T>
DoublyLinkedList<T>::DoublyLinkedList() : head(nullptr) {}

template <class T>
DoublyLinkedList<T>::~DoublyLinkedList() {
   deleteList();
}

template <class T>
DoublyLinkedList<T>::Node::Node(T data) : data(data), next(nullptr), previous(nullptr) {}

template <class T>
bool DoublyLinkedList<T>::insertAtStart(T data) {
    // Creating dynamic memory for the element
    Node *newNode = nullptr;
    newNode = new(std::nothrow) Node(data);

    // Checking if dynamic memory was allocated
    if (!newNode) {
        return false;
    }

    // Inserting new node
    newNode->next = head;
    newNode->previous = nullptr;

    // If list is not empty, new node is indicated as previous
    if (head != nullptr) {
        head->previous = newNode;
    }

    head = newNode;

    return true;
}

template <class T>
bool DoublyLinkedList<T>::insertAtEnd(T data) {
    // Creating dynamic memory for the element
    Node *newNode = nullptr;
    newNode = new(std::nothrow) Node(data);

    // Checking if dynamic memory was allocated
    if (!newNode) {
        return false;
    }

    // Checking if list is empty
    if (head == nullptr) {
        head = newNode;
        return true;
    }

    // Inserting new node
    Node *current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = newNode;
    newNode->previous = current;

    return true;
}

template <class T>
bool DoublyLinkedList<T>::insertAtPosition(T data, unsigned int position) {
    // Inserting at start if position is 0
    if (position == 0) {
        return insertAtStart(data);
    }

    // Moving until finding position
    Node *current = head;
    unsigned int listPosition = 0;

    while (listPosition != position - 1) {
        if (current == nullptr) {
            return false;
        }
        current = current->next;
        listPosition++;
    }

    // Creating dynamic memory for the element
    Node *newNode = nullptr;
    newNode = new(std::nothrow) Node(data);

    // Checking if dynamic memory was allocated
    if (!newNode) {
        return false;
    }

    // Inserting new node
    newNode->next = current->next;
    newNode->previous = current;

    // Reconnecting nodes if it is not last element
    if (current->next != nullptr) {
        current->next->previous = newNode;
    }

    current->next = newNode;

    return true;
}

template <class T>
bool DoublyLinkedList<T>::deleteElement(unsigned int position) {
	// Helper for deleting first position
	if (position == 0) {
		return deleteFromStart();
	}

    // Evaluating if list is empty
    if (head == nullptr) {
        return false;
    }

	//Moving until finding position
	Node *current = head;
	unsigned int listPosition = 0;

	while (listPosition != position - 1) {
		if (current->next == nullptr) {
			return false;
		}
		current = current->next;
		listPosition++;
	}

	// Correcting values in list
	Node *nodeToDelete = current->next;
	current->next = nodeToDelete->next;

    if (nodeToDelete->next != nullptr) {
        nodeToDelete->next->previous = current;
    }

	delete nodeToDelete;
    nodeToDelete = nullptr;
	return true;
}

template <class T>
bool DoublyLinkedList<T>::deleteFromStart() {
    // Evaluating if list is empty
    if (head == nullptr) {
        return false;
    }

    // Deleting first element
    Node *nodeToDelete = head;
    head = head->next;
    head->previous = nullptr;

    delete nodeToDelete;
    nodeToDelete = nullptr;
    return true;
}

template <class T>
bool DoublyLinkedList<T>::deleteFromEnd() {
    // Evaluating if list is empty
    if (head == nullptr) {
        return false;
    }

    // One element in list
    if (head->next == nullptr) {
        return deleteFromStart();
    }

    // Deleting last element
    Node *current = head;

    while (current->next->next != nullptr) {
        current = current->next;
    }

    Node *nodeToDelete = current->next;
    current->next = nullptr;

    delete nodeToDelete;
    nodeToDelete = nullptr;
    return true;
}

template <class T>
bool DoublyLinkedList<T>::deleteList() {
    // Evaluating if list is empty
    if (head == nullptr) {
        return false;
    }

    // Deleting all elements
    Node *current = head;
    Node *nodeToDelete = nullptr;

    while (current != nullptr) {
        nodeToDelete = current;
        current = current->next;

        delete nodeToDelete;
        nodeToDelete = nullptr;
    }

    head = nullptr;
    return true;
}

template <class T>
typename DoublyLinkedList<T>::Node* DoublyLinkedList<T>::find(T data) {
    Node *current = head;

    // Evaluating if list is empty
    if (current == nullptr) {
        return nullptr;
    }

    // Evaluating all elements in list
    while (current != nullptr) {
        if (current->data == data) {
            return current;
        }

        current = current->next;
    }

    // If there is no match, we return nullptr
    return nullptr;
}

template <class T>
void DoublyLinkedList<T>::printList() {
    Node *current = head;

    // Evaluating if list is empty
    if (current == nullptr) {
        return;
    }

    // Printing all elements in list
    while (current != nullptr) {
        std::cout << current->data << std::endl;
        current = current->next;
    }
    
    return;
}