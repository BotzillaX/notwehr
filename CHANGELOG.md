# Changelog

Format nach Keep a Changelog 1.1.0, Versionen nach SemVer 2.0.0.

## [Unreleased]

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
