#include "succession_manager.h"
#include <iostream>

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

static bool isEligible(MemberNode* node, bool allow_jail, MemberNode* exclude) {
    if (!node || node == exclude) return false;
    if (node->is_dead || node->age > 70) return false;
    return allow_jail ? node->in_jail : !node->in_jail;
}

// Busca el primer descendiente elegible por niveles (BFS) dentro de los hijos de 'parent_node'
static MemberNode* findFirstEligibleInDescendants(MemberNode* parent_node, bool allow_jail, MemberNode* exclude) {
    if (!parent_node) return nullptr;
    NodeQueue q;
    if (parent_node->left) q.push(parent_node->left);
    if (parent_node->right) q.push(parent_node->right);

    while (!q.isEmpty()) {
        MemberNode* curr = q.pop();
        if (isEligible(curr, allow_jail, exclude)) {
            return curr;
        }
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
    return nullptr;
}

// Busca cualquier miembro elegible en todo el arbol por niveles
static MemberNode* findAnyEligibleInTree(MemberNode* root, bool allow_jail, MemberNode* exclude) {
    if (!root) return nullptr;
    NodeQueue q;
    q.push(root);

    while (!q.isEmpty()) {
        MemberNode* curr = q.pop();
        if (isEligible(curr, allow_jail, exclude)) {
            return curr;
        }
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
    return nullptr;
}

static bool hasTwoMatchingSuccessors(MemberNode* node, bool allow_jail) {
    if (!node || !node->left || !node->right) return false;
    bool left_ok = !node->left->is_dead && (allow_jail ? node->left->in_jail : !node->left->in_jail);
    bool right_ok = !node->right->is_dead && (allow_jail ? node->right->in_jail : !node->right->in_jail);
    return left_ok && right_ok;
}

static MemberNode* findNearestBossWithTwoSuccessors(MemberNode* root, MemberNode* boss, bool allow_jail) {
    MemberNode* ancestor = boss ? boss->parent : nullptr;
    while (ancestor) {
        if (hasTwoMatchingSuccessors(ancestor, allow_jail)) return ancestor;
        ancestor = ancestor->parent;
    }

    NodeQueue q;
    q.push(root);
    while (!q.isEmpty()) {
        MemberNode* curr = q.pop();
        if (hasTwoMatchingSuccessors(curr, allow_jail)) return curr;
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
    return nullptr;
}

// Aplica la cadena completa de reglas de sucesion (para libres si allow_jail=false, o presos si allow_jail=true)
static MemberNode* findSuccessorByRules(MemberNode* root, MemberNode* boss, bool allow_jail) {
    if (!boss) return findAnyEligibleInTree(root, allow_jail, nullptr);

    // 1. Primer sucesor elegible en el propio arbol del jefe
    MemberNode* candidate = findFirstEligibleInDescendants(boss, allow_jail, boss);
    if (candidate) return candidate;

    // 2 y 3. Arbol del compañero sucesor (hermano); si no tiene sucesores elegibles y el hermano es elegible, toma el puesto
    if (boss->parent) {
        MemberNode* sibling = (boss->parent->left == boss) ? boss->parent->right : boss->parent->left;
        if (sibling) {
            candidate = findFirstEligibleInDescendants(sibling, allow_jail, boss);
            if (candidate) return candidate;
            if (isEligible(sibling, allow_jail, boss)) return sibling;
        }
    }

    // 4. Arbol del compañero sucesor de su anterior jefe (tio); si tampoco tiene sucesores y esta vivo/elegible, toma el puesto
    if (boss->parent && boss->parent->parent) {
        MemberNode* grand_parent = boss->parent->parent;
        MemberNode* uncle = (grand_parent->left == boss->parent) ? grand_parent->right : grand_parent->left;
        if (uncle) {
            candidate = findFirstEligibleInDescendants(uncle, allow_jail, boss);
            if (candidate) return candidate;
            if (isEligible(uncle, allow_jail, boss)) return uncle;
        }
    }

    // 5. Jefe mas cercano con dos sucesores fuera de la carcel (o en carcel en modo respaldo)
    MemberNode* two_succ_boss = findNearestBossWithTwoSuccessors(root, boss, allow_jail);
    if (two_succ_boss) {
        candidate = findFirstEligibleInDescendants(two_succ_boss, allow_jail, boss);
        if (candidate) return candidate;
    }

    // Respaldo: ancestro vivo elegible mas cercano o cualquier miembro elegible en el arbol
    MemberNode* ancestor = boss->parent;
    while (ancestor) {
        if (isEligible(ancestor, allow_jail, boss)) return ancestor;
        ancestor = ancestor->parent;
    }

    return findAnyEligibleInTree(root, allow_jail, boss);
}

static void assignNewBoss(MemberNode* old_boss, MemberNode* new_boss) {
    if (!new_boss || old_boss == new_boss) return;
    if (old_boss) {
        old_boss->is_boss = false;
        old_boss->was_boss = true;
    }
    new_boss->is_boss = true;
    std::cout << "\n[AVISO DE SUCESION] Nuevo Jefe asignado: "
              << new_boss->name << " " << new_boss->last_name
              << " (ID: " << new_boss->id << ")"
              << (new_boss->in_jail ? " [TEMPORAL DESDE PRISION]" : " [LIBRE]")
              << "\n";
}

void evaluateSuccession(MemberNode* root) {
    if (!root) return;

    MemberNode* boss = findCurrentBoss(root);

    // Si no hay ningun jefe asignado actualmente, elegir el primero libre (o preso si no hay libres)
    if (!boss) {
        MemberNode* candidate = findAnyEligibleInTree(root, false, nullptr);
        if (!candidate) candidate = findAnyEligibleInTree(root, true, nullptr);
        if (candidate) {
            assignNewBoss(nullptr, candidate);
        } else {
            std::cout << "[ALERTA] No existe ningun miembro elegible para ser jefe.\n";
        }
        return;
    }

    // Si el jefe actual esta vivo, libre y con edad <= 70, mantiene el puesto
    if (!boss->is_dead && !boss->in_jail && boss->age <= 70) {
        std::cout << "El jefe actual es " << boss->name << " " << boss->last_name
                  << " (ID: " << boss->id << ") y sigue activo.\n";
        return;
    }

    MemberNode* candidate = nullptr;

    // Caso especial: jefe vivo en prision (<= 70).
    // Pasa al primer sucesor libre de su arbol, o a cualquier sucesor libre que exista en la familia.
    if (!boss->is_dead && boss->in_jail && boss->age <= 70) {
        candidate = findFirstEligibleInDescendants(boss, false, boss);
        if (!candidate) {
            candidate = findAnyEligibleInTree(root, false, boss);
        }
        if (candidate) {
            assignNewBoss(boss, candidate);
        } else {
            std::cout << "No hay miembros libres disponibles. "
                      << boss->name << " " << boss->last_name
                      << " (ID: " << boss->id << ") mantiene el liderazgo desde prision.\n";
        }
        return;
    }

    // Caso: jefe murio o paso de los 70 años -> aplicar reglas buscando libres primero
    candidate = findSuccessorByRules(root, boss, false);

    // Si todos los jefes y sucesores libres murieron/no aplican -> buscar en prision empezando desde el mas cercano
    if (!candidate) {
        candidate = findSuccessorByRules(root, boss, true);
    }

    if (candidate) {
        assignNewBoss(boss, candidate);
    } else {
        std::cout << "[ALERTA] No queda ningun sucesor vivo elegible en toda la familia.\n";
    }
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