#include <iostream>

#include "LinkedList.h"
#include <climits>
// Use temp->next when we need to get till last element, not the data. (like appending, destructor)
// Use temp != nullptr when last element is needed.
void LinkedList::Append(int value) {
	Node* newNode = new Node(value); // constructor is convience here, other wise we have to manually initialize newNode data and point next to nullptr
	if (head == nullptr) {
		head = newNode; // if no nodes were created, and this is the first node element then make head = newnode and return
		return; // dont forget to return;
	}
	Node* temp = head;
	while (temp->next != nullptr) {
		temp = temp->next;
	}
	temp->next = newNode;
}

void LinkedList::Create(std::vector<int>& arr) {
	Node* current = head;
	Node* newNode = new Node(arr[0]);
	if (head == nullptr) {
		head = newNode;
		current = head;
	}
	for (int i = 1; i < arr.size(); i++) {
		Node* node = new Node(arr[i]);
		current->next = node;
		current = node;
	}
}

void LinkedList::Display() {
	Node* temp = head;
	while (temp != nullptr) {
		std::cout << temp->data << " --> ";
		temp = temp->next;
	}
	cout << "NULL" << endl;
}

void LinkedList::DisplayRecursively(Node* node) {
	if (node == nullptr)
		return;
	cout << node->data << " ";
	DisplayRecursively(node->next);
}

void LinkedList::DisplayRecursively() {
	DisplayRecursively(this->head);
}

void LinkedList::CountAndSum() {
	int count = 0, sum = 0;
	Node* node = head;
	while (node != nullptr) {
		count++;
		sum += node->data;
		node = node->next;
	}
	cout << "Count and sum are: " << count << " " << sum << endl;
}

int LinkedList::RecursiveCount(Node* node) {
	if (node == nullptr) {
		return 0;
	}
	return RecursiveCount(node->next) + 1;
}

int LinkedList::RecursiveSum(Node* node) {
	if (node == nullptr) {
		return 0;
	}
	return RecursiveSum(node->next) + node->data;
}

void LinkedList::MinAndMax() {
	int max = INT_MIN;
	int min = INT_MAX;
	Node* temp = head;
	while (temp != nullptr) {
		if (temp->data > max) {
			max = temp->data;
		}
		if (temp->data < min) {
			min = temp->data;
		}
		temp = temp->next;
	}
	cout << "Min and Max " << min << " " << max << endl;
}
// Binary search cannot be performed in the linked list, because we cannot find middle element without traversing the list.
// So only Linear search is possible
Node* LinkedList::Search(int key) {
	Node* node = head;
	while (node != nullptr) {
		if (key == node->data) {
			return node;
		}
		node = node->next;
	}
	return nullptr;
}

// Moves the found key into first positions, other elements are moved by one positions not swapped.
// this is called MovetoHead()
// Transposition is swapping of the found element with its previous element.
// Transposition is avoided in linked list because it involves in data changing.
// Move to head is used as it is involved in moving the node itself.
Node* LinkedList::SearchWithMoveToHead(int key) {
	Node* current = head;
	Node* previous = nullptr; // work as tail pointer, 

	while (current != nullptr) {
		if (key == current->data) {
			if (previous != nullptr) { // if its already at the begining no need to move the element to first.
				previous->next = current->next; // Moves the previous element next pointer
				current->next = head; // Make found element pointer to point what head is pointing to, because it will be head next
				head = current; // head is stored as found element
			}
			return current;
		}
		previous = current; // store the current element node information in previous
		current = current->next;
	}
	return nullptr;
}

//void LinkedList::Insert(int value, int pos) {
//	Node* newNode = new Node(value); // Have to create node using new keyword, other compiler thinks it as function declaration not object creation.
//	Node* current = head;
//	int count = 0;
//	if (pos == 0) { // storing the element in first position
//		newNode->next = head;
//		head = newNode;
//	}
//	else {
//		while (current != nullptr) {
//			count++;
//			if (pos == count) {
//				Node* temp = current->next;
//				current->next = newNode;
//				newNode->next = temp;
//				break;
//			}
//			current = current->next;
//		}
//	}
//}

void LinkedList::Insert(int value, int pos) {
	if (pos < 0) {
		cerr << "Invalid position " << endl;
		return;
	}

	// Add new element at the beginning and return
	Node* newNode = new Node(value);
	if (pos == 0) {
		newNode->next = head;
		head = newNode;
		if (tail == nullptr) {
			tail = newNode; // Updating tail for accessing elsewhere
		}
		return;
	}

	// Position is not less than 0, and not equals to 0
	// Position may be out of bound but we have to handle that.
	Node* current = head;
	int count = 0; // count is 0, but we will iterate in loop till pos -1 . because, in the loop, current will move by one position than the expected.
	while (current != nullptr && count < pos - 1) {
		count++;
		current = current->next;
	}
	if (current == nullptr) {
		cerr << "Position out of bounds" << endl;
		delete newNode; // delete memory since we cannot insert the node
		return;
	}
	newNode->next = current->next;
	current->next = newNode;
	// If element is inserted at the last. then update the tail.
	// Currently tail is only tracked when elements are added using insert(), but it has to be updated everywhere such as append().
	if (newNode->next == nullptr) {
		tail = newNode;
	}
}

void LinkedList::Insert(int val) {
	Node* newNode = new Node(val);
	if (head == nullptr) {
		head = newNode;
		tail = newNode;
		return;
	}
	tail->next = newNode;
	tail = newNode;
}

void LinkedList::InsertInASortedList(int value) {
	Node* newNode = new Node(value);
	if (head == nullptr) {
		head = newNode;
		return;
	}
	Node* current = head;
	Node* previous = nullptr;
	while (current != nullptr && current->data <= value) {
		previous = current;
		current = current->next;
	}
	if (current == head) {
		// Element position is suitable at the beginning
		newNode->next = head;
		head = newNode;
	}
	else {
		newNode->next = previous->next;
		previous->next = newNode;
	}
}

void LinkedList::Delete(int pos) {
	if (pos < 1) {
		cerr << "Invalid position" << endl;
		return;
	}

	if (pos == 1) {
		// Delete the first element
		Node* temp = head;
		if (head != nullptr) {
			head = head->next;
			delete temp;
		}
		return;
	}

	Node* current = head;
	for (int i = 0; (i < pos - 2  && current != nullptr); i++) {
		current = current->next;
	}
	if (current == nullptr || current->next == nullptr) {
		cerr << "Out of bound, cannot delete element" << endl;
		return;
	}
	Node* temp = current->next;
	cout << "Deleting element: " << temp->data << endl;
	current->next = temp->next;
	delete temp;
}

bool LinkedList::isSorted() {
	int x = INT_MIN;
	Node* current = head;
	while (current != nullptr) {
		if (x > current->data) {
			cout << "Not sorted " << endl;
			return false;
		}
		x = current->data;
		current = current->next;
	}
	return true;
}

void LinkedList::DeleteDuplicateElements() {
	if (head == nullptr) return;
	Node* current = head;
	Node* nextNode = current->next;
	while (nextNode != nullptr) {
		if (current->data != nextNode->data) {
			current = nextNode;
			nextNode = nextNode->next;
		}
		else {
			current->next = nextNode->next;
			delete nextNode;
			nextNode = nextNode->next;
		}
	}
}

void LinkedList::Reverse() {
	if (head == nullptr) {
		return;
	}
	Node* p = head;
	Node* q = nullptr;
	Node* r = nullptr;

	while (p != nullptr) {
		r = q;
		q = p;
		p = p->next;
		q->next = r;
	}
	head = q;
}

void LinkedList::ReverseUsingAdditionalArray() {
	std::vector<int> arr;
	Node* current = head;
	while (current != nullptr) {
		arr.push_back(current->data);
		current = current->next;
	}
	int i = arr.size() - 1;
	current = head;
	while (current != nullptr) {
		current->data = arr[i--];
		current = current->next;
	}
}

void LinkedList::ReverseUsingRecursion(Node* q) {
	static Node* p = head;
	if (p != nullptr) {
		ReverseUsingRecursion(p);
		p->next = q;
	}
	else {
		head = q;
	}
}

void LinkedList::Merge(LinkedList& second) {
	if (this->head == nullptr) {
		this->head = second.head;
		second.head = nullptr;
		return;
	}
	if (second.head == nullptr) {
		return;
	}
	// Find the head for merged list.
	Node* p = this->head;
	Node* q = second.head;
	// Two additional pointers for tracking last node, and head.
	Node* last = nullptr;
	Node* mergedHead = nullptr;

	if (p->data < q->data) {
		mergedHead = last = p;
		p = p->next;
		last->next = nullptr; // Just for safety check works without it too.
	}
	else {
		mergedHead = last = q;
		q = q->next;
		last->next = nullptr;
	}

	// Once the head is fixed iterate and merge the list till one of the list ends
	while (p != nullptr && q != nullptr) {
		if (p->data < q->data) {
			last->next = p;
			last = p;
			p = p->next;
			last->next = nullptr;
		}
		else {
			last->next = q;
			last = q;
			q = q->next;
			last->next = nullptr;
		}
	}
	if (p != nullptr) {
		last->next = p;
	}

	if (q != nullptr) {
		last->next = q;
	}
	this->head = mergedHead;
	second.head = nullptr; // Without this it  crashes.
	Display();
	/*
	if (this->head == nullptr) {
		head = second.head;
		return;
	}
	if (second.head == nullptr) {
		return;
	}
	Node* firstCurrent = this->head;
	Node* secondCurrent = second.head;
	LinkedList mergeList;
	//mergeList.head = this->head;
	while (firstCurrent != nullptr && secondCurrent != nullptr) {
		if (firstCurrent->data < secondCurrent->data) {
			mergeList.Append(firstCurrent->data);
			firstCurrent = firstCurrent->next;
		}
		else if (firstCurrent->data == secondCurrent->data) {
			mergeList.Append(firstCurrent->data);
			firstCurrent = firstCurrent->next;
			secondCurrent = secondCurrent->next;
		}
		else {
			mergeList.Append(secondCurrent->data);
			secondCurrent = secondCurrent->next;
		}
	}
	while (firstCurrent != nullptr) {
		mergeList.Append(firstCurrent->data);
		firstCurrent = firstCurrent->next;
	}
	while (secondCurrent != nullptr) {
		mergeList.Append(secondCurrent->data);
		secondCurrent = secondCurrent->next;
	}
	this->head = mergeList.head;
	mergeList.head = nullptr;  // Prevent deletion in destructor if applicable
	second.head = nullptr;

	//mergeList.Display();
	*/
}

void LinkedList::Concatenate(LinkedList& second) {
	if (this->head == nullptr) {
		// If the first list is empty, just take over second list
		this->head = second.head;
		second.head = nullptr;
		return;
	}
	Node* current = this->head;
	while (current->next != nullptr) {
		current = current->next;
	}
	current->next = second.head;
	second.head = nullptr; // Optional to head as nullptr as its merged.
}

bool LinkedList::CheckLoop() {
	Node* fast = head;
	Node* slow = head;

	while (fast && fast->next) { // check for fast->next also is valid or not
		fast = fast->next->next;
		slow = slow->next;
		if (fast == slow) {
			return true;
		}
	}
	return false; // If any of the pointer becomes null then there is no loop, it is linear
}

int main()
{
    LinkedList l;
	LinkedList l2;
	//l.Append(5);
	//l.Append(7);
	//l.Append(9);
	//l.Append(11);
	//l.Display();
	//l.MinAndMax();

	std::vector<int> arr = { 1,2,3,4};
	l.Create(arr);
	
	/* Make sure to comment destructor , or remove loop in the linked list, else destructor crashes */
	//Node* t1, *t2;
	//t1 = l.getHead()->next->next;
	//t2 = l.getHead()->next->next->next;
	//t2->next= t1;
	
	//std::vector<int> arr2 = { 4,8,12,16 };
	//l2.Create(arr2);
	//l.Insert(1);
	//l.Insert(2);
	//l.Insert(5);
	//l.InsertInASortedList(5);
	//l.InsertInASortedList(0);
	//l.InsertInASortedList(3);
	//l.InsertInASortedList(3);
	//l.Display();
	//l.Delete(1);
	//l.Display();
	//l.Delete(3);
	//l.Display();
	//l.Delete(4);
	//l.Display();
	//l.Delete(7);
	//cout << l.isSorted() << endl;
	//l.DeleteDuplicateElements();
	//l.Display();
	//l.Reverse();
	//l.Display();
	//l.ReverseUsingAdditionalArray();
	//l.Display();
	//l.Concatenate(l2);
	//l.Merge(l2);
	//l.Display();
	cout << l.CheckLoop() << endl;
}

