# Notwehr – Selbstverteidigung ohne Fahndungsstern (GTA VI)

Ein ScriptHook-VI-Plugin. Wenn dich ein Passant zuerst angreift und du dich wehrst, bekommst du keinen Stern.

## Regeln

| Situation | Ergebnis |
|---|---|
| Passant schubst oder schlägt dich zuerst | du bekommst keinen Stern, solange du dich wehrst |
| Passant greift mit Fäusten oder dem Auto an | Fäuste und Nahkampfwaffen sind erlaubt; schießt du, gibt es wie gewohnt einen Stern |
| Passant zieht eine Waffe (auch ein Messer) | alles ist erlaubt |
| Du greifst zuerst an | Stern wie gewohnt |
| Die Polizei hat schon vor dem Streit gegen dich gekämpft | keine Änderung |
| Du warst schon gesucht | keine Änderung |
| Ein Zeuge ruft später die Polizei | ein Stern bis 60 s nach dem Kampf wird trotzdem gelöscht |

So läuft es ab: Sobald feststeht, dass der andere angefangen hat, setzt der Mod den höchsten Fahndungsstern auf 0. Das ist dieselbe Methode wie bei „Nie gesucht“. Ist der Kampf vorbei, stellt er den alten Wert wieder her.

Hält schon ein anderer Mod den höchsten Stern auf 0, zum Beispiel „Nie gesucht“ in einem Trainer, hält sich dieser Mod raus.

## Einbauen / Ausbauen

- **Einbauen:** `notwehr.asi` nach `<Spiel>\shvi\plugins\` kopieren.
- **Ausbauen:** die Datei löschen oder umbenennen. Alternativ in `<Spiel>\shvi\notwehr.ini` die Zeile `enabled=0` eintragen. Die Datei wird beim Spielstart gelesen.

Im Log `shvi\shvi.log` stehen Zeilen wie diese:

- `notwehr: kampf … zuerst=passant grund=nahkampf waffe=waffe`
- `notwehr: schutz an (cap 5 -> 0)`
- `notwehr: stern 0->1 … -> geloescht`

## Bauen

Du brauchst VS 2022 Build Tools, Ninja und den Quellcode von ScriptHook VI (getestet mit Commit bfb9a3e).

```
cmake -S src -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DSHVI_SDK_ROOT=<scripthook-vi>
cmake --build build
```

## Stand

- Am 10.12.2026 im Spiel bestätigt, mit larp und ScriptHook VI, Spielversion 1.0.2.1.
- Ein Angreifer mit Baseballschläger wurde erkannt, der Zeugenanruf und das Eintreffen der Polizei haben keinen Stern gebracht.

## Quellen

Alle Quellen stehen im Kopf von `src/notwehr.cpp`.

- **Vorbild:** die GTA-V-Mod „Self-defense 1.2“.
- **Spielbefehle:** übernommen aus Kerosene, VCPDFR und dem Ultimate Trainer.
- **Waffenliste:** aus enVI/VIper (LGPL-2.1).

## Lizenz

GPL-3.0-or-later (siehe LICENSE). Der Mod baut auf ScriptHook VI auf, das ebenfalls unter GPL-3.0-or-later steht.
