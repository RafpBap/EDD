#include "succession_manager.h"
#include <iostream>
#include <limits>

// Cola enlazada manual para recorridos por niveles (BFS) sin usar std::vector
struct QueueNode {
    MemberNode* tree_node;
    QueueNode* next;
};

class NodeQueue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    NodeQueue() : front(nullptr), rear(nullptr) {}
    ~NodeQueue() {
        while (!isEmpty()) pop();
    }

    bool isEmpty() const { return front == nullptr; }

    void push(MemberNode* node) {
        if (!node) return;
        QueueNode* qn = new QueueNode{node, nullptr};
        if (!rear) {
            front = rear = qn;
        } else {
            rear->next = qn;
            rear = qn;
        }
    }

    MemberNode* pop() {
        if (isEmpty()) return nullptr;
        QueueNode* temp = front;
        MemberNode* data = temp->tree_node;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return data;
    }
};

MemberNode* findNodeById(MemberNode* root, int id) {
    if (!root) return nullptr;
    if (root->id == id) return root;
    MemberNode* left_res = findNodeById(root->left, id);
    if (left_res) return left_res;
    return findNodeById(root->right, id);
}

MemberNode* findCurrentBoss(MemberNode* root) {
    if (!root) return nullptr;
    if (root->is_boss) return root;
    MemberNode* left_res = findCurrentBoss(root->left);
    if (left_res) return left_res;
    return findCurrentBoss(root->right);
}

static void printAlivePreOrder(MemberNode* node, int depth) {
    if (!node) return;
    if (!node->is_dead) {
        for (int i = 0; i < depth; ++i) std::cout << "  ";
        std::cout << "- [ID " << node->id << "] "
                  << node->name << " " << node->last_name
                  << " | Genero: " << node->gender
                  << " | Edad: " << node->age
                  << (node->in_jail ? " | EN PRISION" : " | LIBRE")
                  << (node->is_boss ? " [JEFE ACTUAL]" : "")
                  << (node->was_boss ? " [EX-JEFE]" : "")
                  << "\n";
    }
    printAlivePreOrder(node->left, depth + 1);
    printAlivePreOrder(node->right, depth + 1);
}

void showSuccessionLine(MemberNode* root) {
    std::cout << "\n--- LINEA DE SUCESION ACTUAL (SOLO MIEMBROS VIVOS) ---\n";
    printAlivePreOrder(root, 0);
}

void updateMemberData(MemberNode* root, int target_id) {
    MemberNode* target = findNodeById(root, target_id);
    if (!target) {
        std::cout << "No se encontro ningun miembro con ID " << target_id << ".\n";
        return;
    }

    int dead_in = 0, jail_in = 0, was_in = 0, is_in = 0;

    std::cout << "\nEditando miembro ID " << target->id
              << " (ID y ID del padre no son modificables)\n";
    std::cout << "Nuevo nombre (actual: " << target->name << "): ";
    std::cin >> target->name;
    std::cout << "Nuevo apellido (actual: " << target->last_name << "): ";
    std::cin >> target->last_name;

    char gender_in;
    do {
        std::cout << "Genero H o M (actual: " << target->gender << "): ";
        std::cin >> gender_in;
    } while (gender_in != 'H' && gender_in != 'M');
    target->gender = gender_in;

    std::cout << "Edad (actual: " << target->age << "): ";
    std::cin >> target->age;
    std::cout << "Esta muerto? (1 = Si, 0 = No): ";
    std::cin >> dead_in;
    std::cout << "Esta en prision? (1 = Si, 0 = No): ";
    std::cin >> jail_in;
    std::cout << "Fue jefe anteriormente? (1 = Si, 0 = No): ";
    std::cin >> was_in;
    std::cout << "Es jefe actual? (1 = Si, 0 = No): ";
    std::cin >> is_in;

    target->is_dead = (dead_in == 1);
    target->in_jail = (jail_in == 1);
    target->was_boss = (was_in == 1);

    if (is_in == 1 && !target->is_boss) {
        MemberNode* prev_boss = findCurrentBoss(root);
        if (prev_boss && prev_boss != target) {
            prev_boss->is_boss = false;
            prev_boss->was_boss = true;
        }
        target->is_boss = true;
    } else if (is_in == 0) {
        target->is_boss = false;
    }

    std::cout << "Datos actualizados correctamente.\n";
}

void evaluateSuccession(MemberNode* root) {
    (void)root;
}