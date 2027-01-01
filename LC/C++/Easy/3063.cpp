/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

/*
we start and if we havent seen the node we initialize it into our ptrs map
next we check our next one,
    if weve seen it before, find its node and increase its value
    then skip that node, stay at curr
*/

class Solution {
public:
    ListNode* frequenciesOfElements(ListNode* head) {
        std::unordered_map<int, ListNode*> ptrs;

        ListNode* curr = head;
        while (curr) {
            ptrs[curr->val] = curr;
            curr->val = 1;

            while (curr->next && ptrs.contains(curr->next->val)) {
                ptrs[curr->next->val]->val++;
                curr->next = curr->next->next;
            }
            curr = curr->next;
        }

        return head;
    }
};