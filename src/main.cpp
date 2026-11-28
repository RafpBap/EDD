#include <iostream>
#include <limits>
#include "tree_node.h"
#include "csv_parser.h"
#include "succession_manager.h"

int main() {
    MemberNode* root = loadFamilyTreeFromCSV("bin/family_data.csv");
    if (!root) {
        root = loadFamilyTreeFromCSV("family_data.csv");
    }

    if (!root) {
        std::cerr << "No se pudo cargar el archivo CSV con los datos de la familia.\n";
        return 1;
    }

    // Evaluacion inicial al arrancar (ej. jefe actual supera los 70 años)
    evaluateSuccession(root);

    int option = 0;
    while (option != 4) {
        std::cout << "\n========================================\n";
        std::cout << "   SISTEMA DE SUCESION DE LA FAMILIA\n";
        std::cout << "========================================\n";
        std::cout << "1. Mostrar linea de sucesion actual (solo vivos)\n";
        std::cout << "2. Verificar y reasignar jefe automaticamente\n";
        std::cout << "3. Modificar datos de un miembro\n";
        std::cout << "4. Salir\n";
        std::cout << "Seleccione una opcion: ";

        if (!(std::cin >> option)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida. Ingrese un numero del 1 al 4.\n";
            continue;
        }

        switch (option) {
            case 1:
                showSuccessionLine(root);
                break;
            case 2:
                evaluateSuccession(root);
                break;
            case 3: {
                int target_id;
                std::cout << "Ingrese el ID del miembro a modificar: ";
                if (std::cin >> target_id) {
                    updateMemberData(root, target_id);
                    evaluateSuccession(root);
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "ID invalido.\n";
                }
                break;
            }
            case 4:
                std::cout << "Cerrando sistema de sucesion...\n";
                break;
            default:
                std::cout << "Opcion no valida. Intente nuevamente.\n";
                break;
        }
    }

    freeTree(root);
    return 0;
}