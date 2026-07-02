/**
 * @file log.cpp
 * @brief Implémentation des fonctions pour la gestion des logs SSH.
 * @version 5.0
 * @date 2026-07-02
 * @author Antigravity
 */

#include "log.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <ctime>
#include <iomanip>

// Prototypes de fonctions d'aide internes
static std::string getLocalHostname();
static void fillCurrentDateTime(DateTime& dt);
static bool parseLogLine(const std::string& line, SSHLogging& log);

/**
 * @fn static std::string getLocalHostname()
 * @brief Récupère le nom de la machine locale.
 * @return std::string Le nom de la machine ou "unknown-host".
 */
static std::string getLocalHostname() {
    char hostname[256];
    if (gethostname(hostname, sizeof(hostname)) == 0) {
        return std::string(hostname);
    }
    return "unknown-host";
}

/**
 * @fn static void fillCurrentDateTime(DateTime& dt)
 * @brief Remplit une structure DateTime avec la date et l'heure actuelles du système.
 * @param dt Référence vers la structure DateTime à remplir.
 */
static void fillCurrentDateTime(DateTime& dt) {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    if (now) {
        char dateBuf[64];
        // Format Month Day (ex: "Jul 02")
        std::strftime(dateBuf, sizeof(dateBuf), "%b %d", now);
        dt.date = dateBuf;
        dt.hour = now->tm_hour;
        dt.minute = now->tm_min;
        dt.second = now->tm_sec;
    } else {
        dt.date = "Unknown";
        dt.hour = 0;
        dt.minute = 0;
        dt.second = 0;
    }
}

/**
 * @fn static bool parseLogLine(const std::string& line, SSHLogging& log)
 * @brief Analyse une ligne de log pour en extraire les informations de connexion SSH.
 * @param line La ligne de log brute à analyser.
 * @param log Référence vers la structure SSHLogging à remplir en cas de succès.
 * @return true Si la ligne a été parsée avec succès.
 * @return false Si la ligne ne correspond pas au format attendu.
 */
static bool parseLogLine(const std::string& line, SSHLogging& log) {
    // Expression régulière 1 : Format avec en-tête syslog complet
    // Ex: "Mar 13 21:37:40 pc-dev bash[16685]: user1 : ssh test@svr.exemple.com -p 2222"
    static const std::regex patternFull(
        R"(^([A-Z][a-z]{2}\s+\d+)\s+(\d{2}):(\d{2}):(\d{2})\s+(\S+)\s+[^:]+:\s+(\S+)\s*:\s*ssh\s+(\S+)@([a-zA-Z0-9.-]+)(?:\s+-p\s+(\d+))?\s*$)"
    );

    // Expression régulière 2 : Format message seul (résultat de journalctl -o cat)
    // Ex: "user1 : ssh test@svr.exemple.com -p 2222"
    static const std::regex patternMessageOnly(
        R"(^(\S+)\s*:\s*ssh\s+(\S+)@([a-zA-Z0-9.-]+)(?:\s+-p\s+(\d+))?\s*$)"
    );

    std::smatch matches;

    if (std::regex_match(line, matches, patternFull)) {
        log._dateTime.date = matches[1].str();
        log._dateTime.hour = std::stoi(matches[2].str());
        log._dateTime.minute = std::stoi(matches[3].str());
        log._dateTime.second = std::stoi(matches[4].str());
        log.hostname = matches[5].str();
        log.username = matches[6].str();
        log.sshUser = matches[7].str();
        log.sshHost = matches[8].str();
        if (matches[9].matched) {
            log.portNumber = std::stoi(matches[9].str());
        } else {
            log.portNumber = 22; // Port par défaut
        }
        return true;
    } 
    else if (std::regex_match(line, matches, patternMessageOnly)) {
        fillCurrentDateTime(log._dateTime);
        log.hostname = getLocalHostname();
        log.username = matches[1].str();
        log.sshUser = matches[2].str();
        log.sshHost = matches[3].str();
        if (matches[4].matched) {
            log.portNumber = std::stoi(matches[4].str());
        } else {
            log.portNumber = 22; // Port par défaut
        }
        return true;
    }

    return false;
}

std::vector<SSHLogging> recupererLogsSSH() {
    std::vector<SSHLogging> logs;
    char buffer[512];
    
    // 1. Essayer la commande journalctl -u ssh -o cat (recommandée)
    std::string cmd = "journalctl -u ssh -o cat 2>/dev/null";
    FILE* fp = popen(cmd.c_str(), "r");
    if (fp) {
        while (fgets(buffer, sizeof(buffer), fp) != nullptr) {
            std::string line(buffer);
            if (!line.empty() && line.back() == '\n') line.pop_back();
            if (!line.empty() && line.back() == '\r') line.pop_back();
            
            SSHLogging log;
            if (parseLogLine(line, log)) {
                logs.push_back(log);
            }
        }
        pclose(fp);
    }
    
    // 2. Si aucun log trouvé, tenter via l'identifiant syslog 'ssh' avec -o cat
    if (logs.empty()) {
        cmd = "journalctl -t ssh -o cat 2>/dev/null";
        fp = popen(cmd.c_str(), "r");
        if (fp) {
            while (fgets(buffer, sizeof(buffer), fp) != nullptr) {
                std::string line(buffer);
                if (!line.empty() && line.back() == '\n') line.pop_back();
                if (!line.empty() && line.back() == '\r') line.pop_back();
                
                SSHLogging log;
                if (parseLogLine(line, log)) {
                    logs.push_back(log);
                }
            }
            pclose(fp);
        }
    }
    
    // 3. Tenter sans "-o cat" au cas où l'en-tête syslog complet est requis/présent
    if (logs.empty()) {
        cmd = "journalctl -t ssh -n 50 --no-pager 2>/dev/null";
        fp = popen(cmd.c_str(), "r");
        if (fp) {
            while (fgets(buffer, sizeof(buffer), fp) != nullptr) {
                std::string line(buffer);
                if (!line.empty() && line.back() == '\n') line.pop_back();
                if (!line.empty() && line.back() == '\r') line.pop_back();
                
                // Ignorer les lignes informatives de journalctl
                if (line.find("Hint:") != std::string::npos ||
                    line.find("Users in groups") != std::string::npos ||
                    line.find("Pass -q") != std::string::npos ||
                    line.find("-- No entries --") != std::string::npos) {
                    continue;
                }
                
                SSHLogging log;
                if (parseLogLine(line, log)) {
                    logs.push_back(log);
                }
            }
            pclose(fp);
        }
    }
    
    return logs;
}

int sshLog() {
    std::cout << "\n======================================================================\n";
    std::cout << "               VISUALISATION DES LOGS SSH (JOURNALCTL)\n";
    std::cout << "======================================================================\n";
    
    std::vector<SSHLogging> logs = recupererLogsSSH();
    
    if (logs.empty()) {
        std::cout << "[INFO] Aucun log SSH n'a pu être récupéré depuis le journal système.\n";
        std::cout << "       (Vérifiez que vous avez les permissions de lecture pour journalctl\n";
        std::cout << "        ou générez des logs tests via: logger -t ssh \"user : ssh user@host\")\n";
        std::cout << "======================================================================\n";
        return 0;
    }
    
    for (const auto& log : logs) {
        std::cout << "[" << log._dateTime.date << " " 
                  << std::setw(2) << std::setfill('0') << log._dateTime.hour << ":"
                  << std::setw(2) << std::setfill('0') << log._dateTime.minute << ":"
                  << std::setw(2) << std::setfill('0') << log._dateTime.second << "] "
                  << "Machine locale: " << log.hostname << " | "
                  << "Utilisateur: " << log.username << " -> ssh " 
                  << log.sshUser << "@" << log.sshHost << " -p " << log.portNumber << "\n";
    }
    
    std::cout << "======================================================================\n";
    std::cout << "Total logs SSH parsés et affichés : " << logs.size() << "\n";
    std::cout << "======================================================================\n";
    
    return static_cast<int>(logs.size());
}

int sauvegarderLogSSH(const SSHLogging& log) {
    const char* homeDir = std::getenv("HOME");
    if (!homeDir) {
        std::cerr << "[ERREUR] Impossible de récupérer la variable d'environnement HOME.\n";
        return -1;
    }
    
    std::string filePath = std::string(homeDir) + "/ssh_connexion.txt";
    std::ofstream outFile(filePath, std::ios::app);
    if (!outFile.is_open()) {
        std::cerr << "[ERREUR] Impossible d'ouvrir ou de créer le fichier " << filePath << "\n";
        return -2;
    }
    
    outFile << "Date: " << log._dateTime.date << " "
            << std::setw(2) << std::setfill('0') << log._dateTime.hour << ":"
            << std::setw(2) << std::setfill('0') << log._dateTime.minute << ":"
            << std::setw(2) << std::setfill('0') << log._dateTime.second
            << " | Machine locale: " << log.hostname
            << " | Utilisateur local: " << log.username
            << " | Connexion SSH: " << log.sshUser << "@" << log.sshHost
            << " | Port: " << log.portNumber << "\n";
            
    outFile.close();
    return 0;
}
