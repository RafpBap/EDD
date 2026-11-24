#ifndef TREE_NODE_H
#define TREE_NODE_H

#include <string>

struct MemberNode {
    int id;
    std::string name;
    std::string last_name;
    char gender; // 'H' o 'M'
    int age;
    int id_boss;
    bool is_dead;
    bool in_jail;
    bool was_boss;
    bool is_boss;

    MemberNode* left;   // Primer sucesor
    MemberNode* right;  // Segundo sucesor
    MemberNode* parent; // Puntero al jefe directo (facilita subir en el arbol)

    MemberNode(int _id, std::string _name, std::string _last, char _gender,
               int _age, int _id_boss, bool _dead, bool _jail, bool _was, bool _is)
        : id(_id), name(_name), last_name(_last), gender(_gender),
          age(_age), id_boss(_id_boss), is_dead(_dead), in_jail(_jail),
          was_boss(_was), is_boss(_is), left(nullptr), right(nullptr), parent(nullptr) {}
};

#endif