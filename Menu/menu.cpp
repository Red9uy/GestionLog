/**
 * @file menu.cpp
 * @brief Implémentation du menu utilisateur et de sa logique d'exécution.
 * @version 5.0
 * @date 2026-07-02
 * @author Antigravity
 */

#include "menu.h"
#include "../Logs/log.h"
#include <iostream>

void afficherMenu() {
    std::cout << "\n============================================\n";
    std::cout << "           APPLICATION GESTIONLOG           \n";
    std::cout << "============================================\n";
    std::cout << "1. Visualiser les logs SSH\n";
    std::cout << "2. Enregistrer les logs SSH dans ssh_connexion.txt\n";
    std::cout << "3. Visualiser les logs SUDO (REQ005 - Optionnel)\n";
    std::cout << "4. Quitter\n";
    std::cout << "============================================\n";
}

int choisirLog(int choixLog) {
    switch (choixLog) {
        case 1: {
            sshLog();
            break;
        }
        case 2: {
            std::cout << "\n[En cours] Récupération et enregistrement des logs SSH...\n";
            std::vector<SSHLogging> logs = recupererLogsSSH();
            if (logs.empty()) {
                std::cout << "[Info] Aucun log SSH trouvé à enregistrer.\n";
            } else {
                int successCount = 0;
                for (const auto& log : logs) {
                    if (sauvegarderLogSSH(log) == 0) {
                        successCount++;
                    }
                }
                std::cout << "[Succès] " << successCount << " log(s) SSH enregistré(s) dans ~/ssh_connexion.txt\n";
            }
            break;
        }
        case 3: {
            std::cout << "\n============================================\n";
            std::cout << "      VISUALISATION DES LOGS SUDO (REQ005)  \n";
            std::cout << "============================================\n";
            std::cout << "[Info] Cette fonctionnalité (REQ005) est prévue mais non encore implémentée.\n";
            std::cout << "============================================\n";
            break;
        }
        case 4:
            std::cout << "\nAu revoir !\n";
            return -1;
        default:
            std::cout << "\n[Erreur] Choix invalide. Veuillez saisir un nombre entre 1 et 4.\n";
            break;
    }
    return 0;
}
