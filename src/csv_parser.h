#ifndef CSV_PARSER_H
#define CSV_PARSER_H

#include <string>
#include "tree_node.h"

MemberNode* loadFamilyTreeFromCSV(const std::string& file_path);
void freeTree(MemberNode* root);

#endif