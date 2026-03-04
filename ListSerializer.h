#pragma once

#include "ListNode.h"
#include <fstream>
#include <forward_list>
#include <vector>

namespace muonhoryo {
	class ListSerializer final{

	public:
		static ListNode* DeserializeListByPath(const std::string& filePath, bool binary = false);
		static void SerializeList(ListNode& list_head, const std::string& fileOut);

		static int GetIndexOfNode(const ListNode& list, const ListNode* target);

		static const char DelimSym = ':';
		static const unsigned int VecBufferBlockSize = 100;

	private:
		static std::ifstream OpenFile_Read(const std::string& filePath, bool& success, bool binary = false);
		static ListNode* GetHead(std::ifstream& file, std::forward_list<int>& randIndexes);
		static ListNode* DeserListAndGetEnd(std::ifstream& file, std::forward_list<int>& randIndexes, ListNode& head, size_t& listSize);
		static void FillRandRefers(ListNode& head, ListNode& end ,std::forward_list<int>& randIndexes, size_t listSize);
		static std::vector<std::vector<ListNode*>> GetBlockArray(ListNode& head, size_t listSize);
		static void FillRandsOnBlcArr(ListNode& end, std::vector<std::vector<ListNode*>>& blockArray, std::forward_list<int>& randIndexes, size_t listSize);
		static ListNode* ParseNode(const std::string& nodeStr, int& randIndex);
		static const ListNode* GetNodeAtIndex(const ListNode& list, size_t index);

		static std::ofstream OpenFile_Write(const std::string& filePath, bool& success);
		static size_t GetListSize(const ListNode& list);
		static void FillRandIndexes(const ListNode& list,std::vector<int>& rands);
		static void SerializeNodes(std::ofstream& fileStream, const ListNode& list, const std::vector<int>& rands);
		static std::string NodeToStr(const ListNode& node, int rand);

		ListSerializer(){}

	};
}