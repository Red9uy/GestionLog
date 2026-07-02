/**
 * @file log.h
 * @brief Déclaration des structures et fonctions pour la gestion des logs SSH.
 * @version 5.0
 * @date 2026-07-02
 * @author Antigravity
 */

#ifndef LOG_H
#define LOG_H

#include <string>
#include <vector>

/**
 * @struct DateTime
 * @brief Structure représentant la date et l'heure d'un événement de log.
 */
struct DateTime {
    std::string date; ///< Date sous forme textuelle (ex: "Mar 13")
    int hour;         ///< Heures (0-23)
    int minute;       ///< Minutes (0-59)
    int second;       ///< Secondes (0-59)
};

/**
 * @struct SSHLogging
 * @brief Structure stockant les informations extraites d'une tentative de connexion SSH.
 */
struct SSHLogging {
    std::string hostname;  ///< Nom de la machine locale
    std::string username;  ///< Nom de l'utilisateur local
    std::string sshUser;   ///< Nom d'utilisateur pour la connexion SSH
    std::string sshHost;   ///< Serveur/Hôte de destination
    int portNumber;        ///< Port de connexion SSH
    DateTime _dateTime;    ///< Date et heure de l'événement
};

/**
 * @fn int sshLog()
 * @brief Récupère, parse et affiche en direct les logs de connexion SSH.
 * @return int Le nombre de logs affichés, ou un code d'erreur négatif.
 */
int sshLog();

/**
 * @fn int sauvegarderLogSSH(const SSHLogging& log)
 * @brief Enregistre les informations d'un log SSH dans le fichier personnel de l'utilisateur.
 * @param log La structure SSHLogging contenant les informations à enregistrer.
 * @return int 0 en cas de succès, ou un code d'erreur négatif.
 */
int sauvegarderLogSSH(const SSHLogging& log);

/**
 * @fn std::vector<SSHLogging> recupererLogsSSH()
 * @brief Récupère tous les logs SSH disponibles via journalctl et les retourne sous forme de vecteur.
 * @return std::vector<SSHLogging> Un vecteur de structures SSHLogging.
 */
std::vector<SSHLogging> recupererLogsSSH();

#endif // LOG_H
