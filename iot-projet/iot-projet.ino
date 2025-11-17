#include "WiFi.h"

void setup() {
  Serial.begin(115200); // initialisation du moniteur serie
  
  // configuration du mode WiFi
  WiFi.mode(WIFI_STA); // mode Station (necessaire pour scanner)
  WiFi.disconnect(); // assurer qu'on n'est connecte a rien
  delay(100);
  
  Serial.println("Setup termine. Pret a scanner.");
}

void loop() {
  Serial.println("Lancement du scan WiFi...");
  
  // WiFi.scanNetworks() lance le scan.
  // 'true' signifie un scan asynchrone (non-bloquant), 
  int n = WiFi.scanNetworks(); // retourne le nombre de reseaux trouves

  Serial.println("Scan termine.");
  
  if (n == 0) {
    Serial.println("Aucun reseau trouve.");
  } else {
    Serial.print(n);
    Serial.println(" reseaux trouves (avant filtrage):");
    
    // boucle sur les resultats du scan
    for (int i = 0; i < n; ++i) {
      
      // on recupere l'adresse mac BSSID brute (tableau de 6 octets)
      uint8_t* bssid = WiFi.BSSID(i); 

      // --- LE FILTRE (base sur la MAC) ---
      //
      // on verifie le 2eme bit (0x02) du premier octet (bssid[0])
      // si ce bit est a 1 ( (bssid[0] & 0x02) != 0 ), 
      // c'est une adresse "Locale Admin" (LAA) -> un mobile.
      //
      if ((bssid[0] & 0x02) != 0) {
        continue; // on ignore ce reseau (c'est un mobile)
      }
      
      // si on arrive ici, c'est une adresse "Universelle" (UAA) -> fixe.
      Serial.print("  [OK] ");
      
      // 1. SSID (Nom du reseau)
      Serial.print(WiFi.SSID(i));
      
      // 3. RSSI (Force du signal)
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(" dBm) ");
      
      // 2. BSSID (Adresse MAC)
      Serial.print("BSSID: ");
      Serial.print(WiFi.BSSIDstr(i));
      
      // 4. Canal
      Serial.print(" Canal: ");
      Serial.println(WiFi.channel(i));
    }
  }
  
  Serial.println("\n--------------------------------\n");
  delay(10000); 
}
