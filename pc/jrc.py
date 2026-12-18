import sys
import time
import serial

PORT = "/dev/ttyACM0"      # Windows : "COM3"
BAUD = 115200

COULEURS = {
    "0": "éteint", "1": "rouge", "2": "verte", "3": "jaune",
    "4": "bleue", "5": "magenta", "6": "cyan", "7": "blanc",
}


class ModuleJoueur:
    def __init__(self, port=PORT, baud=BAUD):
        self.ser = serial.Serial(port, baud, timeout=1)
        time.sleep(2)                      # l'Arduino redémarre à l'ouverture du port
        self.ser.reset_input_buffer()

    def envoyer(self, trame: str):
        """Envoie une trame suivie de CR LF."""
        print(f"-> {trame!r}")
        self.ser.write(trame.encode("ascii") + b"\r\n")

    def recevoir(self, timeout=1.0):
        """Lit une ligne terminée par LF. Retourne None si timeout."""
        self.ser.timeout = timeout
        ligne = self.ser.read_until(b"\n")
        if not ligne.endswith(b"\n"):
            print("<- (rien reçu)")
            return None
        texte = ligne.decode("ascii", errors="replace").strip()
        print(f"<- {texte!r}")
        return texte

    # ---- Trames du CDC ----
    def reset(self):
        """'R' + CR + LF"""
        self.envoyer("R")

    def jeu_a(self, bouton: int, couleur_bouton: int, couleur_autres: int):
        """'A' + n° bouton (1-4) + couleur bouton (0-7) + couleur autres (0-7)"""
        assert 1 <= bouton <= 4 and 0 <= couleur_bouton <= 7 and 0 <= couleur_autres <= 7
        self.envoyer(f"A{bouton}{couleur_bouton}{couleur_autres}")
        return self.recevoir(timeout=2 + 1)      # 2 s max + marge -> attend 'E'

    def jeu_b(self, couleur_bouton: int, couleur_autres: int):
        """'B' + couleur bouton (0-7) + couleur autres (0-7)"""
        assert 0 <= couleur_bouton <= 7 and 0 <= couleur_autres <= 7
        self.envoyer(f"B{couleur_bouton}{couleur_autres}")
        return self.recevoir(timeout=15 + 1)     # 15 s max + marge -> attend 'E'

    def info(self, identifiant: int):
        """'V' + id : 0=n° série, 1=dernier_temps, 2=nb_appui_incorrect,
        3=nb_appui_valide, 4=temps_moyen"""
        assert 0 <= identifiant <= 4
        self.envoyer(f"V{identifiant}")
        return self.recevoir()

    def fermer(self):
        self.ser.close()


def menu(mj: ModuleJoueur):
    while True:
        print("\n1) Reset   2) Jeu A   3) Jeu B   4) Informations   5) Trame invalide   0) Quitter")
        choix = input("> ").strip()

        if choix == "1":
            mj.reset()
        elif choix == "2":
            b = int(input("Bouton à appuyer (1-4) : "))
            c1 = int(input("Couleur LED bouton (0-7) : "))
            c2 = int(input("Couleur autres LEDs (0-7) : "))
            mj.jeu_a(b, c1, c2)
        elif choix == "3":
            c1 = int(input("Couleur LED bouton (0-7) : "))
            c2 = int(input("Couleur autres LEDs (0-7) : "))
            mj.jeu_b(c1, c2)
        elif choix == "4":
            i = int(input("ID (0=série 1=dernier_temps 2=incorrects 3=valides 4=temps_moyen) : "))
            mj.info(i)
        elif choix == "5":
            mj.envoyer("Z")
            mj.recevoir()
        elif choix == "0":
            break


if __name__ == "__main__":
    port = sys.argv[1] if len(sys.argv) > 1 else PORT
    mj = ModuleJoueur(port)
    try:
        menu(mj)
    finally:
        mj.fermer()