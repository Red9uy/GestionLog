/**
 * @file menu.h
 * @brief Déclaration des fonctions du menu utilisateur.
 * @version 5.0
 * @date 2026-07-02
 * @author Antigravity
 */

#ifndef MENU_H
#define MENU_H

/**
 * @fn void afficherMenu()
 * @brief Affiche les options du menu principal de l'application.
 */
void afficherMenu();

/**
 * @fn int choisirLog(int choixLog)
 * @brief Gère la logique d'exécution selon l'option choisie dans le menu.
 * @param choixLog L'option sélectionnée par l'utilisateur.
 * @return int 0 pour continuer, -1 pour quitter l'application.
 */
int choisirLog(int choixLog);

#endif // MENU_H
