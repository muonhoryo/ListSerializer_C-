
#include "ListSerializer.h"
#include <iostream>
#include <forward_list>

using namespace muonhoryo;
using namespace std;

ListNode* ListSerializer::DeserializeListByPath(const std::string& filePath, bool binary ) {
	bool successFlag=true;
	ifstream fileStream = OpenFile_Read(filePath, successFlag, binary);
	if (!successFlag)
		return nullptr;

	forward_list<int> randIndexes;
	ListNode* head = GetHead(fileStream, randIndexes);
	if (head == nullptr)
		return nullptr;

	size_t listSize = 1;
	ListNode* end = DeserListAndGetEnd(fileStream, randIndexes, *head, listSize);

	if (end != nullptr) {

		FillRandRefers(*head, *end, randIndexes, listSize);
	}

	return head;
}

std::ifstream ListSerializer::OpenFile_Read(const std::string& filePath, bool& success, bool binary) {

	ios_base::openmode fileMode = binary ? ios::in | ios::binary : ios::in;
	ifstream fileStream = ifstream(filePath, fileMode);
	if (!fileStream.is_open()) {
		cout << "Cant open file" << endl;
		success = false;
	}
	return fileStream;
}
ListNode* ListSerializer::GetHead(std::ifstream& file, std::forward_list<int>& randIndexes){

	string inputStr;
	std::getline(file, inputStr);
	int index;
	ListNode* head = ParseNode(inputStr, index);
	randIndexes.push_front(index);
	if (head == nullptr) {
		cout << "Cant parse head node" << endl;
		return nullptr;
	}

	return head;
}
ListNode* ListSerializer::DeserListAndGetEnd(std::ifstream& file, std::forward_list<int>& randIndexes, ListNode& head, size_t& listSize) {

	ListNode* prev = &head;
	ListNode* next = nullptr;
	listSize = 1;
	string inputStr;
	int randIndex;
	while (std::getline(file, inputStr)) {

		next = ParseNode(inputStr, randIndex);
		if (next == nullptr) {
			cout << "Cant parse node: " << inputStr << endl;
			continue;
		}
		randIndexes.push_front(randIndex);

		prev->next = next;
		next->prev = prev;
		prev = next;
		++listSize;
	}
	return next;
}
void ListSerializer::FillRandRefers(ListNode& head, ListNode& end, std::forward_list<int>& randIndexes, size_t listSize) {

	auto nodesBuffer = GetBlockArray(head, listSize);
	FillRandsOnBlcArr(end, nodesBuffer, randIndexes,listSize);
}
std::vector<std::vector<ListNode*>> ListSerializer::GetBlockArray(ListNode& head, size_t listSize) {

	size_t blocksCount = ceil((double)listSize / (double)VecBufferBlockSize);
	vector<vector<ListNode*>> nodeBuffer = vector<vector<ListNode*>>(blocksCount);
	ListNode* node = &head;
	for (int i = 0;i < blocksCount;++i) {
		nodeBuffer[i] = vector<ListNode*>(VecBufferBlockSize);
		for (int j = 0;j < VecBufferBlockSize;++j) {
			if (node == nullptr)
				break;

			nodeBuffer[i][j] = node;
			node = node->next;
		}
	}
	return nodeBuffer;
}
void ListSerializer::FillRandsOnBlcArr(ListNode& end, std::vector<std::vector<ListNode*>>& blockArray, std::forward_list<int>& randIndexes, size_t listSize) {
	
	size_t blockIndex;
	size_t elIndex;
	ListNode* node = &end;
	int index = randIndexes.front();
	while (!randIndexes.empty()) {
		index = randIndexes.front();
		randIndexes.pop_front();
		if (index >= 0 && index < listSize) {

			blockIndex = index / VecBufferBlockSize;
			elIndex = index % VecBufferBlockSize;
			node->rand = blockArray[blockIndex][elIndex];
		}
		node = node->prev;
	}
}
const ListNode* ListSerializer::GetNodeAtIndex(const ListNode& list, size_t index) {

	const ListNode* node = &list;
	for (size_t i = 0;i < index;++i) {
		if (node->next == nullptr)
			return nullptr;

		node = node->next;
	}
	return node;
}

ListNode* ListSerializer::ParseNode(const std::string& nodeStr,int& randIndex) {
	
	size_t delimIndex = nodeStr.find(DelimSym);
	if (delimIndex == string::npos) {
		return nullptr;
	}

	ListNode& node = *new ListNode();

	const char* subStr = nodeStr.c_str();
	node.data = string(subStr, delimIndex);

	subStr += delimIndex+1;
	try {
		randIndex = stoi(subStr);
	}
	catch (exception ex) {
		cout << "Cant parse node: " << nodeStr << endl;
		return nullptr;
	}
	return &node;
}