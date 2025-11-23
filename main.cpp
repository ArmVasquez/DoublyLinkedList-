#include <iostream>
#include "DoublyLinkedList.h"

int main() {
	std::cout << "Programa para lista ligada simple" << std::endl;
	DoublyLinkedList<int> lista;

	lista.insertAtStart(1);
	lista.insertAtStart(2);
	lista.insertAtEnd(4);
	lista.insertAtPosition(3, 0);
	lista.insertAtPosition(6, 2);
	lista.insertAtPosition(7, 3);
	lista.insertAtPosition(5, 4);
	lista.insertAtPosition(15, 10);

	// Using iterator to print list
	for (DoublyLinkedList<int>::Iterator it = lista.begin(); it != lista.end(); ++it) {
		std::cout << *it << std::endl;
	}

	// Using printList method to print list
	//lista.printList();
	
	lista.deleteElement(0);
	lista.deleteElement(2);
	lista.deleteFromStart();
	lista.deleteFromEnd();

	lista.printList();

	lista.deleteList();

	return 0;
}