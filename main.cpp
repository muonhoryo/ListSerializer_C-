
#include "ListSerializer.h"

#include <random>
#include <iostream>

const int ListCount = 1000;
const int StringMaxCount = 1000;

std::string GetRandomStr() {
	int count = abs(rand()% StringMaxCount)+1;
	char* str = new char[count+1];
	str[count] = '\0';
	for (int i = 0;i < count;++i) {
		str[i] = (rand() % 29)+97;
	}
	return std::string(str);
}
int GetRandomIndex() {
	if (rand() % 2 == 0)
		return -1;

	return rand() % ListCount;
}

std::vector<std::pair<std::string, int>>& FillFile(const std::string& filePath) {

	std::ofstream file(filePath,std::ios::binary);
	file.clear();

	auto testList = new std::vector<std::pair<std::string, int>>(ListCount);
	char* splitStr = new char('\n');
	for (int i = 0;i < ListCount;++i) {

		std::string str = GetRandomStr();
		file.write(str.c_str(),str.size());
		file.write(&muonhoryo::ListSerializer::DelimSym,1);
		int index = GetRandomIndex();
		std::string indexStr = std::to_string(index);
		file.write(indexStr.c_str(),indexStr.size());
		file.write(splitStr, 1);
		(*testList)[i] = std::pair<std::string, int>(str, index);
	}
	return *testList;
}

void PrintList(const muonhoryo::ListNode& head) {

	const muonhoryo::ListNode* curr = &head;
	while (curr != nullptr) {
		std::cout << "Data: " << curr->data << " ___ Rand data: " << ((curr->rand == nullptr) ? "null" : curr->rand->data) << std::endl;
		curr = curr->next;
	}
}

bool ValidateNode(const muonhoryo::ListNode& node, std::pair<std::string, int>& value, const muonhoryo::ListNode& list) {

	if (node.data.compare(value.first) != 0)
		return false;

	int index = muonhoryo::ListSerializer::GetIndexOfNode(list, node.rand);
	return index == value.second || value.second >= ListCount;
}
bool ValidateList(const muonhoryo::ListNode& head, std::vector<std::pair<std::string, int>>& testList) {

	const muonhoryo::ListNode* curr = &head;
	for (int i = 0;i < testList.size();++i) {
		if (!ValidateNode(*curr, testList[i], head))
			return false;
		curr = curr->next;
	}
	return true;
}

int main()
{
	auto& list = FillFile("inlet.in");
	auto head =  muonhoryo::ListSerializer::DeserializeListByPath("inlet.in");
	PrintList(*head);
	if (ValidateList(*head, list)) {

		std::cout << "Data of list is valide" << std::endl;
	}
	else {

		std::cout << "Data of list is invalide!!!" << std::endl;
	}
	muonhoryo::ListSerializer::SerializeList(*head, "outlet.out");
}
