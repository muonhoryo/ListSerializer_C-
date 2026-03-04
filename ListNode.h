#pragma once

#include <string>

namespace muonhoryo {
	struct ListNode {
		ListNode* prev = nullptr;
		ListNode* next = nullptr;
		ListNode* rand = nullptr;
		std::string data;
	};
}