#ifndef SUCCESSION_MANAGER_H
#define SUCCESSION_MANAGER_H

#include "tree_node.h"

MemberNode* findNodeById(MemberNode* root, int id);
MemberNode* findCurrentBoss(MemberNode* root);
void showSuccessionLine(MemberNode* root);
void updateMemberData(MemberNode* root, int target_id);
void evaluateSuccession(MemberNode* root);

#endif