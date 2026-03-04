
#include "ListSerializer.h"
#include <iostream>

using namespace muonhoryo;
using namespace std;

void ListSerializer::SerializeList(ListNode& list_head, const std::string& fileOut) {

	bool successFlag = true;
	ofstream fileStream = OpenFile_Write(fileOut, successFlag);
	if (!successFlag)
		return;

	size_t size = GetListSize(list_head);
	std::vector<int> rands = std::vector<int>(size);
	FillRandIndexes(list_head, rands);
	SerializeNodes(fileStream, list_head, rands);
}

std::ofstream ListSerializer::OpenFile_Write(const std::string& filePath, bool& success) {

	std::ofstream fileStream = std::ofstream(filePath, ios::out | ios::binary);
	if (!fileStream.is_open()) {
		cout << "Cant open file" << endl;
		success = false;
	}
	return fileStream;
}
size_t ListSerializer::GetListSize(const ListNode& list) {
	size_t size = 1;
	const ListNode* next = list.next;
	while (next != nullptr) {
		next = next->next;
		++size;
	}
	return size;
}
void ListSerializer::FillRandIndexes(const ListNode& head, std::vector<int>& rands) {
	const ListNode* curr = &head;
	size_t i = 0;
	while (curr != nullptr) {
		rands[i] = GetIndexOfNode(head,curr->rand);
		++i;
		curr = curr->next;
	}
}
int ListSerializer::GetIndexOfNode(const ListNode& list, const ListNode* target) {
	if (target == nullptr)
		return -1;

	const ListNode* curr = &list;
	int i = 0;
	while (curr != nullptr) {
		if (curr == target)
			return i;
		++i;
		curr = curr->next;
	}
	return -1;
}
void ListSerializer::SerializeNodes(std::ofstream& fileStream, const ListNode& list, const std::vector<int>& rands) {
	
	const ListNode* curr = &list;
	size_t i = 0;
	string str;
	while (curr != nullptr) {
		str = NodeToStr(*curr, rands[i]);
		fileStream.write(str.data(),str.size());
		++i;
		curr = curr->next;
	}
}
std::string ListSerializer::NodeToStr(const ListNode& node, int rand) {
	
	size_t strLen = 2;
	size_t dataLen = node.data.size();
	strLen += dataLen;
	
	string randStr = to_string(rand);
	size_t randStrLen = randStr.size();
	strLen += randStrLen;

	char* str = new char[strLen + 1];
	char* offset = str;

	memcpy(offset, node.data.c_str(), strLen);
	offset += dataLen;
	
	*offset = DelimSym;
	++offset;

	memcpy(offset, randStr.c_str(), randStrLen);
	offset += randStrLen;

	*offset = '\n';
	++offset;
	*offset = '\0';
	return string(str);
}