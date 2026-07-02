/**
 * @file main.cpp
 * @brief Point d'entrée principal de l'application GestionLog.
 * @version 5.0
 * @date 2026-07-02
 * @author Antigravity
 */

#include "Menu/menu.h"
#include <iostream>
#include <limits>

/**
 * @fn int main()
 * @brief Fonction principale qui lance la boucle interactive du menu.
 * @return int Code de sortie du programme (0 pour un arrêt normal).
 */
int main() {
    int choix = 0;
    int statut = 0;
    
    do {
        afficherMenu();
        std::cout << "Entrez votre choix : ";
        if (!(std::cin >> choix)) {
            // Gérer les entrées non numériques
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n[Erreur] Saisie incorrecte. Veuillez entrer un nombre.\n";
            continue;
        }
        
        statut = choisirLog(choix);
    } while (statut != -1);
    
    return 0;
}
