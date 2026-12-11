# Changelog

Format nach Keep a Changelog 1.1.0, Versionen nach SemVer 2.0.0.

## [Unreleased]

## [1.1.2] - 2026-12-11
### Behoben
- Ruckeln durch abstürzende Abfrage `GET_MELEE_TARGET_FOR_PED` (shvi.log „native 0x56490000AFEC26A4 faulted … +0x4BEB0AA, data address 0x3C0“, auch zu Fuß). Ursache im Maschinencode gelesen: Die Abfrage liest die Aufgaben-Liste des Peds (Komponente 0x46, Nachschlagen 0x144DA10F0) ohne Null-Prüfung; viele Peds in der Nähe haben diese Liste nicht. Jetzt wird nur noch gefragt, wenn das Spiel den Ped selbst als im Nahkampf meldet: `IS_PED_IN_MELEE_COMBAT` oder `IS_PED_PERFORMING_MELEE_ACTION(ped, -1, 0)`. Beide prüfen dieselbe Liste mit Null-Prüfung (0x142144CE4, 0x144BE73E0). Dieselbe Absicherung nutzt ShadesMenu (shades_features.cpp:4549, :3340-3347).

### Geändert
- Beleg-Zeile alle 30 s heißt jetzt „nahkampf-abfrage gefragt=… uebersprungen=…“.

### Entfernt
- Die Absicherung aus 1.1.1 (Peds im Fahrzeug überspringen). Sie war wirkungslos: 8 286 Abstürze der Abfrage in 5 Minuten trotz Absicherung (Log 11.12. 12:28–12:33).

## [1.1.1] - 2026-12-11
### Behoben
- Starkes Ruckeln bis 0,2 fps beim Fahren (z. B. lange Brücke): Die Abfrage `GET_MELEE_TARGET_FOR_PED` stürzte im Spielcode ab (bis 10 700-mal pro Minute, shvi.log „native 0x56490000AFEC26A4 faulted“). Sie wird für NPCs und den Spieler im Fahrzeug nicht mehr gestellt. Beleg-Zeile alle 30 s im Log: „nahkampf-abfrage gefragt=… im_auto_uebersprungen=…“.

## [1.1.0] - 2026-12-10
### Hinzugefügt
- ini `deckel` (Standard 1 = wie bisher). `deckel=0`: Schutz ohne die globale Sterne-Obergrenze; stattdessen werden während der Notwehr die Polizei-Akten des Spielers (`_CLEAR_PED_LAW_RECORDS_FOR_FACTION`, wie im Spielskript gunnut) und aufkommende Sterne gelöscht. Grund: Die Obergrenze gilt für alle gesuchten Peds, auch für den Angreifer, dem der Mod Polizei-hilft Sterne gibt (Maschinencode 0x14582F080 / 0x1409AF380). Ungetestet.

## [1.0.1] - 2026-12-10
### Geändert
- Erste Log-Zeile „notwehr: geladen v1.0.1“ (Regel aus REGELN.md).

## [1.0.0] - 2026-12-10
### Hinzugefügt
- Notwehr ohne Stern: Wer zuerst handgreiflich wird, ist schuld. Hat der Angreifer nur Fäuste oder ein Auto, sind nur Fäuste und Nahkampfwaffen erlaubt. Hat er eine Waffe, ist alles erlaubt. Polizei, die vorher schon gekämpft hat, oder ein bestehender Fahndungsstatus heißt: keine Änderung.
- Die Obergrenze für Sterne geht schon ab Beginn der Notwehr auf 0. So bringen auch Zeugenanruf und eintreffende Polizei keinen Stern. Nachlauf: 60 s.
- Eigenständiges Plugin mit Ausschalter in notwehr.ini (enabled=0). Ist die Obergrenze schon durch einen anderen Mod auf 0 gesetzt, hält sich der Mod heraus.
