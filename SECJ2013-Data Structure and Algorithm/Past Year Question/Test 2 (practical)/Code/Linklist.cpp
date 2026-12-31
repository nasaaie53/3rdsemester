
#include <iostream>
using namespace std;


class Node {
	public:
		char data;
		Node* next;
		Node* prev;
};


class List {
	private:
		Node* head;

	public:
		List() { head = NULL; }
		bool IsEmpty() { return head == NULL; }

		Node* InsertNode(char x);
		Node* InsertXNode(char x);
		Node* InsertInBetweenNode(char x, char y, char z);
		int SwapFrontLastNode();
		int FindNode(char x);
		int DeleteFirstNode();
		int DeleteLastNode();
		void DisplayList();
		~List();
};


Node* List::InsertNode(char x) {
	Node* currNode = head;
	Node* prevNode = NULL;

	while (currNode && x > currNode->data) {
		prevNode = currNode;
		currNode = currNode->next;
	}

	Node* newNode = new Node;
	newNode->data = x;
	newNode->next = currNode;
	newNode->prev = prevNode;

	if (prevNode != NULL)
		prevNode->next = newNode;
	else
		head = newNode;

	if (currNode != NULL)
		currNode->prev = newNode;

	return newNode;
}


Node* List::InsertXNode(char x) {
	Node* newNode = new Node;
	newNode->data = x;
	newNode->prev = NULL;
	newNode->next = head;

	if (head != NULL)
		head->prev = newNode;

	head = newNode;

	return newNode;
}


int List::SwapFrontLastNode() {
	Node* currNode = head;

	if (head == NULL || head->next == NULL)
		return 0;

	while (currNode->next != NULL)
		currNode = currNode->next;

	cout << head->data << "  " << currNode->data << endl;

	char temp = head->data;
	head->data = currNode->data;
	currNode->data = temp;

	return 0;
}


Node* List::InsertInBetweenNode(char x, char y, char z) {
	Node* currNode = head;
	Node* prevNode = NULL;

	while (currNode && currNode->data != z) {
		prevNode = currNode;
		currNode = currNode->next;
	}

	Node* newNode = new Node;
	newNode->data = x;
	newNode->next = currNode;
	newNode->prev = prevNode;

	if (prevNode != NULL)
		prevNode->next = newNode;
	else
		head = newNode;

	if (currNode != NULL)
		currNode->prev = newNode;

	return newNode;
}


int List::FindNode(char x) {
	Node* currNode = head;
	int currIndex = 1;

	while (currNode && currNode->data != x) {
		currNode = currNode->next;
		currIndex++;
	}

	if (currNode)
		return currIndex;
	else
		return 0;
}


int List::DeleteFirstNode() {
	if (head == NULL)
		return 0;

	Node* currNode = head;
	head = head->next;

	if (head != NULL)
		head->prev = NULL;

	delete currNode;
	return 0;
}


int List::DeleteLastNode() {
	Node* currNode = head;
	int currIndex = 1;

	if (head == NULL)
		return 0;

	while (currNode->next != NULL) {
		currNode = currNode->next;
		currIndex++;
	}

	cout << "\n DELETED NODE :" << currNode->data << endl;

	if (currNode->prev != NULL)
		currNode->prev->next = NULL;
	else
		head = NULL;

	delete currNode;
	return currIndex;
}


void List::DisplayList() {
	cout << " == Display List == " << endl;

	int num = 0;
	Node* currNode = head;

	while (currNode != NULL) {
		cout << currNode->data << endl;
		currNode = currNode->next;
		num++;
	}

	cout << " The number of nodes in the list :" << num << endl;
}


List::~List() {
	Node* currNode = head;

	while (currNode != NULL) {
		Node* nextNode = currNode->next;
		delete currNode;
		currNode = nextNode;
	}

	head = NULL;
}


int main() {
	char choice = ' ';
	List list;

	// Initial list
	list.InsertNode('A');
	list.InsertNode('B');
	list.InsertNode('C');
	list.InsertNode('D');
	list.InsertNode('E');
	list.InsertNode('F');
	list.InsertNode('G');

	cout << "The initial list" << endl;
	list.DisplayList();

	cout << "--------------------------------\n";

	while (choice != '/') {
		cout << "Choose choice [a - e]: ";
		cin >> choice;

		if (choice == 'a') {
			cout << "Delete the first node\n";
			list.DeleteFirstNode();
		}
		else if (choice == 'b') {
			cout << "Delete the last node\n";
			list.DeleteLastNode();
		}
		else if (choice == 'c') {
			cout << "Insert X at first node\n";
			list.InsertXNode('X');
		}
		else if (choice == 'd') {
			cout << "Insert Y between D and E\n";
			list.InsertInBetweenNode('Y', 'D', 'E');
		}
		else if (choice == 'e') {
			cout << "Swap first and last nodes\n";
			list.SwapFrontLastNode();
		}
		else
			cout << "Not in choice\n";

		if (choice >= 'a' && choice <= 'e')
			list.DisplayList();
	}

	return 0;
}
