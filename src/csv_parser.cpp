#include "csv_parser.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Estructura auxiliar enlazada (sin usar std::vector)
struct NodeList {
    MemberNode* data;
    NodeList* next;
};

static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

MemberNode* loadFamilyTreeFromCSV(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << file_path << "\n";
        return nullptr;
    }

    std::string line;
    std::getline(file, line); // Ignorar cabecera

    NodeList* head = nullptr;
    NodeList* tail = nullptr;

    while (std::getline(file, line)) {
        if (trim(line).empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::string cols[10];
        int idx = 0;

        while (std::getline(ss, token, ',') && idx < 10) {
            cols[idx++] = trim(token);
        }

        if (idx < 10) continue;

        MemberNode* new_node = new MemberNode(
            std::stoi(cols[0]),
            cols[1],
            cols[2],
            cols[3][0],
            std::stoi(cols[4]),
            std::stoi(cols[5]),
            std::stoi(cols[6]) == 1,
            std::stoi(cols[7]) == 1,
            std::stoi(cols[8]) == 1,
            std::stoi(cols[9]) == 1
        );

        NodeList* item = new NodeList{new_node, nullptr};
        if (!head) {
            head = tail = item;
        } else {
            tail->next = item;
            tail = item;
        }
    }
    file.close();

    MemberNode* root = nullptr;

    // Vincular padres e hijos
    for (NodeList* curr = head; curr != nullptr; curr = curr->next) {
        if (curr->data->id_boss == 0) {
            root = curr->data;
        } else {
            for (NodeList* search = head; search != nullptr; search = search->next) {
                if (search->data->id == curr->data->id_boss) {
                    curr->data->parent = search->data;
                    if (!search->data->left) {
                        search->data->left = curr->data;
                    } else if (!search->data->right) {
                        search->data->right = curr->data;
                    }
                    break;
                }
            }
        }
    }

    // Liberar la lista auxiliar
    while (head) {
        NodeList* temp = head;
        head = head->next;
        delete temp;
    }

    return root;
}

void freeTree(MemberNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}