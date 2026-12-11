// Notwehr - self-defence without a wanted star (GTA VI, ScriptHook VI plugin). GPL-3.0-or-later, see LICENSE.
// Copyright (C) 2026 the Notwehr contributors. Built on ScriptHook VI (modpapi, GPL-3.0-or-later).
//
// Rules (Kevin, 10.12.2026):
//   * whoever gets physical first is to blame; words do not count
//   * a passer-by shoves / hits you first  -> no star for fighting back
//   * he attacks with fists or a car       -> you may use fists or melee weapons; a gun = normal star
//   * he draws any weapon (knife too)      -> anything is allowed
//   * you start it                         -> normal star
//   * police fought you before the fight   -> no change
//   * you were already wanted              -> no change
//   * a witness calls the police later     -> a star up to 60 s after the fight is still cleared
//
// [eigene Loesung] "who attacked first" has no GTA VI precedent (GitHub search 10.12.2026); the GTA V mod
// "Self-defense 1.2" (gta5-mods.com/scripts/self-defence) is the model. Built only from natives other GTA VI mods
// call in game:
//   GET_PLAYER_WANTED_LEVEL / CLEAR_PLAYER_WANTED_LEVEL / SET_MAX_WANTED_LEVEL (cap 0 = "never wanted")
//                                                          - Ultimate Trainer player.neverwanted (in game, 2026-12)
//   cap 0 + clear ends a chase, clear alone may only drop one star - [Beleg offen: in Kerosene KNOWN-LIMITS.md
//                                                          (lokale Kopie 08.12., 60 Zeilen) nicht gefunden; WISSEN 10.12.]
//   GET_MAX_WANTED_LEVEL saved and restored                 - VCPDFR src/game.cpp:623-640
//   IS_PED_IN_COMBAT(ped, target), flickers -> hold 4 s     - Kerosene src/visuals.cpp:338-357, selftest.cpp:96
//   HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(victim, attacker, TRUE, FALSE) - Kerosene src/engine_vicehook.cpp:125
//   IS_PED_RAGDOLL                                          - Kerosene src/engine_vicehook.cpp:134
//   GET_CURRENT_PED_WEAPON(ped, Hash* in a 16-byte buffer, 0, FALSE) - Kerosene src/weapons.cpp:122-126
//   unarmed = 0x5595784F                                    - Kerosene src/weapons.cpp:61
//   melee = enVI category 0                                 - weapon_list.inc header
//   police = relationship group 0xA49E591C (COP)            - Kerosene research/bodyguards/POLICE.md
//   plugin entry / script fiber                             - ScriptHook VI samples/trainer/trainer_main.cpp:368-374
// Test 10.12.2026 14:23 (log): a witness report shows a hollow star while GET_PLAYER_WANTED_LEVEL still reads 0,
// and arriving police gave 2 stars. Therefore the cap goes to 0 as soon as the self-defence episode opens.
// Confirmed in game by Kevin 10.12.2026 ("das funktioniert").
//
// v1.1.0 (10.12.2026 evening): ini deckel=0 = protect WITHOUT the cap. Why: SET_MAX_WANTED_LEVEL is one global for
//   every wanted ped (game exe build 1794606036: 0x14582F080 stores it at 0x14A0206CC/C8; the wanted update
//   0x1409AF380 clamps EVERY wanted component to it). With the cap at 0 the Polizei-hilft mod cannot give the
//   attacker stars. With deckel=0 the player is kept clean the way the game's own script does it when an NPC is the
//   criminal: _CLEAR_PED_LAW_RECORDS_FOR_FACTION(player, "LAW" 0x11CA4541, 0, 1) (gunnut,
//   Kieron-Austin/GTA6-Decompiled-Scripts @65fc5aa prog16_77edab43.c:6394; 57 uses in 25 game scripts, Chiev
//   natives.json) + CLEAR_PLAYER_WANTED_LEVEL when a star shows or witnesses are active (ARE_WITNESSES_ACTIVE,
//   SDK natives_full.hpp:10355). [Vermutung] until tested: that this is as tight as the cap. deckel=1 = as before.
//
// v1.1.2 (11.12.2026): GET_MELEE_TARGET_FOR_PED is asked only for a ped that the game itself reports as fighting hand
//   to hand. Why (game exe build 1794606036, ImageBase 0x140000000, read with pefile + capstone):
//   * handler 0x144BCB5B0 -> 0x144BEB080: `mov ecx,[ped+0x9C]; call 0x144DA10F0; mov r14,[rax+0x3C0]` (0x144BEB0AA)
//     with no null check. 0x144DA10F0 is the lookup of ped component no. 0x46 (the ped's task list: task ids at
//     +0x352, count +0x3B8, id bit mask +0x3C0, task manager +0x650). It returns 0 when (id & 0x3E0000) != 0x60000 or
//     the table slot is 0xFFFF -> read of address 0x3C0 = the fault in shvi.log ("native 0x56490000AFEC26A4 faulted ...
//     +0x4BEB0AA, data address 0x3C0", 104 237 times in the logs up to 11.12.). Such peds are real: better-gore's
//     lab logged peds within 40 m with id 0046xxxx / 0086xxxx "ohne komponente" (same lookup, shvi-20261210-215029.log).
//   * the function only ever returns a target when task 0x8B (0x144BEB0EE) or task 0x89 (0x144BEB188) runs.
//   * IS_PED_IN_MELEE_COMBAT (0x144BD0AF0 -> 0x142144CD0) does the same lookup WITH a null check (`test rax,rax; je`
//     at 0x142144CE4) and is true only when task 0x89 exists and has a target.
//     IS_PED_PERFORMING_MELEE_ACTION (0x144BD1300 -> 0x144BE73C0) likewise (null check at 0x144BE73E0); with p1 = -1,
//     p2 = 0 it is true when task 0x8B exists and has an action (0x144BE73FE-0x144BE7426).
//   So: either of them true -> the component exists -> GET_MELEE_TARGET_FOR_PED cannot fault there. Both false -> not
//   asked. The same guard before the same native, in another GTA VI mod: ShadesMenu (nass01900, 35654a6, no licence:
//   evidence only, no code taken) src/features/shades_features.cpp:4549 (NPC: IS_PED_IN_MELEE_COMBAT(p) &&
//   GET_MELEE_TARGET_FOR_PED(p) == player) and :3340-3347 (player: IS_PED_IN_MELEE_COMBAT ||
//   IS_PED_PERFORMING_MELEE_ACTION(player, -1, 0)). Game script use: health_billionaire_house_attack_ambusher
//   (chiev-vi nativedb script_hashes.tsv:2860).
//   [Vermutung] nothing is lost: a ped with task 0x8B but without an action entry ([task+0x128] == 0) and without
//   task 0x89 is no longer asked. Proof line every 30 s: "nahkampf-abfrage gefragt=<n> uebersprungen=<n>"; shvi.log
//   must show 0 lines "native 0x56490000AFEC26A4 faulted".
//   The v1.1.1 guard (skip peds in vehicles) is gone: it had no effect (log 11.12. 12:28-12:33: 8 286 faults with it).
//
// Off switch: delete/rename notwehr.asi, or put "enabled=0" into <game>\shvi\notwehr.ini.
// If something else already holds the cap at 0 (a trainer's "never wanted"), the mod stays out.
#include <shvi/natives_full.hpp>
#include <shvi/platform.h>
#include <shvi/shvi.hpp>

#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

namespace {

namespace N = shvi::nativedb::all;
using Ref = shvi_entity_ref;

// ---------------------------------------------------------------- tuning ([eigene Loesung], tuned from the log)
constexpr const char* kVersion = "1.1.2";
constexpr std::uint32_t kScanMs = 250;        // scan gate; wanted reacts within a quarter second
constexpr float kRadius = 25.0f;              // peds farther away are not part of the fight
constexpr float kForget = 40.0f;              // attacker this far away: fight over
constexpr std::uint32_t kHoldMs = 4000;       // IS_PED_IN_COMBAT flickers (Kerosene visuals.cpp:338-339: 4 s)
constexpr std::uint32_t kFightEndMs = 10000;  // 10 s without hostility: fight over
constexpr std::uint32_t kAfterMs = 60000;     // witness calls the police later: star up to 60 s after still cleared
constexpr float kShoveDist = 2.5f;            // ragdoll with this ped this close = shove
constexpr std::size_t kMaxTracked = 32;
constexpr std::uint32_t kCopGroup = 0xA49E591Cu;  // Kerosene research/bodyguards/POLICE.md
constexpr std::uint32_t kUnarmed = 0x5595784Fu;   // Kerosene src/weapons.cpp:61

struct WeaponRow {
    std::uint32_t hash;
    int cat;
    const char* name;
    int line;
};
#include "weapon_list.inc"

// ---------------------------------------------------------------- helpers
void Log(const char* fmt, ...) {
    const shvi_api* a = shvi::api();
    if (!a || !a->log) return;
    char body[900];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(body, sizeof(body), fmt, ap);
    va_end(ap);
    char line[920];
    std::snprintf(line, sizeof(line), "notwehr: %s", body);
    a->log(line);
}

std::uint32_t NowMs() {
    using namespace std::chrono;
    return static_cast<std::uint32_t>(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}

bool Valid(const Ref& r) { return r.lo != 0 || r.hi != 0; }
bool Same(const Ref& a, const Ref& b) { return a.lo == b.lo && a.hi == b.hi; }

enum class Arm : std::uint8_t { Fist, Melee, Gun };

Arm ClassOf(std::uint32_t h) {
    if (h == 0 || h == kUnarmed) return Arm::Fist;
    for (const WeaponRow& w : kWeaponRows)
        if (w.hash == h) return w.cat == 0 ? Arm::Melee : Arm::Gun;
    return Arm::Gun;  // unknown hash: counts as a weapon
}

std::uint32_t CurrentWeapon(const Ref& p) {
    alignas(16) std::uint64_t out[2] = {};
    N::GET_CURRENT_PED_WEAPON(p, reinterpret_cast<std::uint64_t>(out), 0, false);
    return static_cast<std::uint32_t>(out[0]);
}

float Dist(const Ref& a, const Ref& b) {
    const auto p = N::GET_ENTITY_COORDS(a, false), q = N::GET_ENTITY_COORDS(b, false);
    const float dx = p.x - q.x, dy = p.y - q.y, dz = p.z - q.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// ---------------------------------------------------------------- state
struct Track {
    Ref ped{};
    bool baseMeHit = false, baseHimHit = false;  // damage flags already set when first seen: old, ignored
    std::uint32_t hisFirstMs = 0;                // he attacked me first seen (0 = never)
    std::uint32_t myFirstMs = 0;                 // I attacked him first seen (0 = never)
    std::uint32_t lastHostileMs = 0;
    const char* reason = "";
    bool armed = false;     // he had any weapon at any point (then guns are allowed)
    bool rammed = false;    // he attacked from a vehicle
    bool exceeded = false;  // I used more force than allowed: no protection for this fight
    bool logged = false;
};

std::vector<Track> g_tracks;
int g_lastWanted = 0;
bool g_capLowered = false;
int g_savedCap = 5;
std::uint32_t g_lastDefenceMs = 0, g_defStartMs = 0, g_copStartMs = 0, g_copLastMs = 0;
int g_wantedAtStart = 0;
bool g_foreignCap = false;  // cap was 0 before we touched it (trainer "never wanted"): stay out
bool g_useCap = true;       // ini deckel (1 = cap 0 while defending, 0 = clear only)
bool g_hasWit = false, g_hasRec = false, g_noCapOn = false;
std::uint32_t g_noCapLogMs = 0;
int g_noCapClears = 0;
constexpr std::int32_t kLawFaction = 0x11CA4541;  // "LAW"

bool HimFirst(const Track& t) { return t.hisFirstMs != 0 && (t.myFirstMs == 0 || t.hisFirstMs < t.myFirstMs); }

Track* Find(const Ref& p) {
    for (Track& t : g_tracks)
        if (Same(t.ped, p)) return &t;
    return nullptr;
}

void RestoreCap(const char* why) {
    if (!g_capLowered) return;
    const int cap = g_savedCap > 0 ? g_savedCap : 5;
    N::SET_MAX_WANTED_LEVEL(cap);
    g_capLowered = false;
    Log("cap zurueck auf %d (%s)", cap, why);
}

void Reset(const char* why) {
    RestoreCap(why);
    g_tracks.clear();
    g_lastWanted = 0;
    g_lastDefenceMs = g_defStartMs = g_copStartMs = g_copLastMs = 0;
    g_wantedAtStart = 0;
    g_noCapOn = false;
}

// v1.1.2: guard before GET_MELEE_TARGET_FOR_PED (reason, addresses and sources: file header).
unsigned g_meleeAsked = 0, g_meleeSkipped = 0;
std::uint32_t g_meleeLogMs = 0;

Ref MeleeTargetOf(const Ref& ped) {
    if (!N::IS_PED_IN_MELEE_COMBAT(ped) && !N::IS_PED_PERFORMING_MELEE_ACTION(ped, -1, 0)) {
        ++g_meleeSkipped;
        return Ref{};
    }
    ++g_meleeAsked;
    return N::GET_MELEE_TARGET_FOR_PED(ped);
}

void Scan(const Ref& me, std::uint32_t now) {
    if (now - g_meleeLogMs > 30000) {
        if (g_meleeAsked || g_meleeSkipped)
            Log("nahkampf-abfrage gefragt=%u uebersprungen=%u (letzte 30 s)", g_meleeAsked, g_meleeSkipped);
        g_meleeAsked = g_meleeSkipped = 0;
        g_meleeLogMs = now;
    }
    // 1) nearby peds -> update tracks
    std::vector<Ref> buf(512);
    int n = shvi::world_get_all(SHVI_ENTITY_PED, buf.data(), static_cast<int>(buf.size()));
    if (n < 0) n = 0;
    if (n > static_cast<int>(buf.size())) n = static_cast<int>(buf.size());
    bool copFighting = false;
    const Ref myMeleeTarget = MeleeTargetOf(me);
    const bool meRagdoll = N::IS_PED_RAGDOLL(me);
    const Arm myArm = ClassOf(CurrentWeapon(me));
    const bool meShooting = N::IS_PED_SHOOTING(me);

    for (int i = 0; i < n; ++i) {
        const Ref p = buf[static_cast<std::size_t>(i)];
        if (!Valid(p) || Same(p, me)) continue;
        const float d = Dist(p, me);
        if (d > kRadius) continue;
        if (N::IS_ENTITY_DEAD(p)) continue;
        const bool hisCombat = N::IS_PED_IN_COMBAT(p, me);
        if (N::GET_PED_RELATIONSHIP_GROUP_HASH(p) == kCopGroup) {
            if (hisCombat) copFighting = true;
            continue;
        }
        Track* t = Find(p);
        const bool meHit = N::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(me, p, true, false);
        const bool himHit = N::HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(p, me, true, false);
        const bool hisMelee = Same(MeleeTargetOf(p), me);
        if (!t) {
            if (!hisCombat && !hisMelee && !meHit && !himHit && !(meRagdoll && d < kShoveDist)) continue;
            if (g_tracks.size() >= kMaxTracked) g_tracks.erase(g_tracks.begin());
            Track nt;
            nt.ped = p;
            nt.baseMeHit = meHit;
            nt.baseHimHit = himHit;
            g_tracks.push_back(nt);
            t = &g_tracks.back();
        }
        const char* hisReason = nullptr;
        if (meHit && !t->baseMeHit) hisReason = "schaden";
        else if (hisMelee) hisReason = "nahkampf";
        else if (meRagdoll && d < kShoveDist && !Same(myMeleeTarget, p)) hisReason = "schubser";
        else if (hisCombat) hisReason = "kampf";
        const char* myReason = nullptr;
        if (himHit && !t->baseHimHit) myReason = "schaden";
        else if (Same(myMeleeTarget, p)) myReason = "nahkampf";

        if (hisReason || hisCombat) t->lastHostileMs = now;
        if (hisReason && t->hisFirstMs == 0) t->hisFirstMs = now, t->reason = hisReason;
        if (myReason && t->myFirstMs == 0) t->myFirstMs = now;
        if (t->hisFirstMs != 0 && t->hisFirstMs == t->myFirstMs) t->hisFirstMs = now + 1;  // unclear -> mine

        if (hisReason || hisCombat) {
            if (ClassOf(CurrentWeapon(p)) != Arm::Fist) t->armed = true;
            if (N::IS_PED_IN_ANY_VEHICLE(p, false, false, false)) t->rammed = true;
        }
        if (HimFirst(*t) && !t->armed && myArm == Arm::Gun && meShooting && !t->exceeded) {
            t->exceeded = true;
            Log("ueberschritten ped=%08llX (schusswaffe gegen %s)", static_cast<unsigned long long>(p.lo),
                t->rammed ? "auto" : "faust");
        }
        if ((t->hisFirstMs || t->myFirstMs) && !t->logged) {
            t->logged = true;
            Log("kampf ped=%08llX zuerst=%s grund=%s waffe=%s auto=%d dist=%.1f", static_cast<unsigned long long>(p.lo),
                HimFirst(*t) ? "passant" : "spieler", HimFirst(*t) ? t->reason : (myReason ? myReason : "?"),
                t->armed ? "waffe" : "faust", t->rammed ? 1 : 0, d);
        }
    }

    // 2) drop finished fights
    for (std::size_t i = 0; i < g_tracks.size();) {
        Track& t = g_tracks[i];
        const bool gone = !N::DOES_ENTITY_EXIST(t.ped) || Dist(t.ped, me) > kForget;
        const bool quiet = t.lastHostileMs != 0 ? (now - t.lastHostileMs > kFightEndMs) : (t.myFirstMs == 0 && t.hisFirstMs == 0);
        if (gone || quiet) {
            if (t.logged) Log("ende ped=%08llX (%s)", static_cast<unsigned long long>(t.ped.lo), gone ? "weg" : "ruhig");
            g_tracks.erase(g_tracks.begin() + static_cast<std::ptrdiff_t>(i));
        } else {
            ++i;
        }
    }

    // 3) is a self-defence fight open?
    bool defence = false;
    const Track* why = nullptr;
    for (const Track& t : g_tracks) {
        if (!HimFirst(t) || t.exceeded) continue;
        if (now - t.lastHostileMs > kHoldMs + kFightEndMs) continue;
        if (!t.armed && myArm == Arm::Gun && meShooting) continue;
        defence = true;
        why = &t;
        break;
    }
    if (defence) g_lastDefenceMs = now;
    bool iStarted = false;
    for (const Track& t : g_tracks)
        if (!HimFirst(t) && t.myFirstMs != 0 && t.myFirstMs > g_lastDefenceMs) iStarted = true;
    const bool after = !defence && g_lastDefenceMs != 0 && now - g_lastDefenceMs < kAfterMs && !iStarted;

    // 4) the star
    const bool episode = defence || after;
    if (copFighting) {
        if (!g_copStartMs) g_copStartMs = now;
        g_copLastMs = now;
    } else if (g_copStartMs && now - g_copLastMs > kHoldMs) {
        g_copStartMs = 0;
    }
    const int wanted = N::GET_PLAYER_WANTED_LEVEL(me);
    if (episode && !g_defStartMs) {
        g_defStartMs = now;
        g_wantedAtStart = g_lastWanted;
        g_foreignCap = !g_capLowered && N::GET_MAX_WANTED_LEVEL() == 0;
        if (g_foreignCap) Log("cap ist schon 0 (anderer Mod, z. B. Nie gesucht) - halte mich raus");
    }
    if (!episode) g_defStartMs = 0;
    const bool policeFirst = g_copStartMs && g_defStartMs && g_copStartMs <= g_defStartMs;
    const bool protect = episode && !policeFirst && g_wantedAtStart == 0 && !g_foreignCap;
    if (protect && !g_useCap && !g_noCapOn) {
        g_noCapOn = true;
        g_noCapClears = 0;
        Log("schutz an (ohne deckel, sterne werden geloescht; cap bleibt %d) ped=%08llX grund=%s waffe=%s", N::GET_MAX_WANTED_LEVEL(),
            static_cast<unsigned long long>(why ? why->ped.lo : 0), why ? why->reason : "nachlauf",
            why && why->armed ? "waffe" : "faust");
    }
    if (!protect && g_noCapOn) {
        g_noCapOn = false;
        Log("schutz aus (ohne deckel) loeschungen=%d (%s)", g_noCapClears, policeFirst ? "polizei zuerst" : "kampf vorbei");
    }
    if (protect && g_useCap && !g_capLowered) {
        g_savedCap = N::GET_MAX_WANTED_LEVEL();
        g_capLowered = true;
        N::SET_MAX_WANTED_LEVEL(0);
        Log("schutz an (cap %d -> 0) ped=%08llX grund=%s waffe=%s", g_savedCap,
            static_cast<unsigned long long>(why ? why->ped.lo : 0), why ? why->reason : "nachlauf",
            why && why->armed ? "waffe" : "faust");
    }
    if (wanted > 0 && wanted != g_lastWanted && episode)
        Log("stern %d->%d notwehr=%s nachlauf_s=%.1f polizei=%d polizei_zuerst=%d vorher=%d -> %s", g_lastWanted, wanted,
            defence ? "ja" : "nachlauf", g_lastDefenceMs ? (now - g_lastDefenceMs) / 1000.0 : -1.0, copFighting ? 1 : 0,
            policeFirst ? 1 : 0, g_wantedAtStart, protect ? "geloescht" : "bleibt");
    else if (wanted > 0 && g_lastWanted == 0)
        Log("stern 0->%d ohne notwehr (selbst_angefangen=%d) -> bleibt", wanted, iStarted ? 1 : 0);
    if (protect && wanted > 0 && g_useCap) {
        N::SET_MAX_WANTED_LEVEL(0);
        N::CLEAR_PLAYER_WANTED_LEVEL(me);
        Log("geloescht readback=wanted=%d", N::GET_PLAYER_WANTED_LEVEL(me));
    }
    if (protect && !g_useCap) {
        const bool wit = g_hasWit && N::ARE_WITNESSES_ACTIVE(me);
        if (wanted > 0 || wit) {
            if (g_hasRec) shvi::nativedb::_UNNAMED::_CLEAR_PED_LAW_RECORDS_FOR_FACTION(me, kLawFaction, false, true);
            if (wanted > 0) N::CLEAR_PLAYER_WANTED_LEVEL(me);
            ++g_noCapClears;
            if (wanted > 0 || now - g_noCapLogMs > 2000) {
                g_noCapLogMs = now;
                Log("geloescht ohne deckel stern=%d zeugen=%d akten_geloescht=%d readback=wanted=%d zeugen=%d", wanted, wit ? 1 : 0,
                    g_hasRec ? 1 : 0, N::GET_PLAYER_WANTED_LEVEL(me), g_hasWit && N::ARE_WITNESSES_ACTIVE(me) ? 1 : 0);
            }
        }
    }
    if (g_capLowered && !protect) RestoreCap(policeFirst ? "polizei zuerst" : "kampf vorbei");
    g_lastWanted = N::GET_PLAYER_WANTED_LEVEL(me);
}

bool ReadEnabled(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        std::ofstream o(path);
        o << "# Notwehr: enabled=1 an, enabled=0 aus (wird beim Spielstart gelesen)\nenabled=1\n"
             "# deckel=1: Sterne-Obergrenze 0 waehrend der Notwehr (wie v1.0). deckel=0: ohne Obergrenze, Sterne werden\n"
             "# geloescht - noetig, damit der Mod Polizei-hilft dem Angreifer Sterne geben kann.\ndeckel=1\n";
        return true;
    }
    bool enabled = true;
    std::string line;
    while (std::getline(f, line)) {
        if (line.rfind("enabled=", 0) == 0) enabled = line.substr(8, 1) != "0";
        else if (line.rfind("deckel=", 0) == 0) g_useCap = line.substr(7, 1) != "0";
    }
    return enabled;
}

const char* const kNeeds[] = {"PLAYER_PED_ID", "GET_PLAYER_WANTED_LEVEL", "CLEAR_PLAYER_WANTED_LEVEL", "SET_MAX_WANTED_LEVEL",
                              "GET_MAX_WANTED_LEVEL", "IS_PED_IN_COMBAT", "HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY",
                              "GET_MELEE_TARGET_FOR_PED", "IS_PED_IN_MELEE_COMBAT",
                              "IS_PED_PERFORMING_MELEE_ACTION", "IS_PED_RAGDOLL", "GET_CURRENT_PED_WEAPON", "IS_PED_SHOOTING",
                              "GET_PED_RELATIONSHIP_GROUP_HASH", "IS_ENTITY_DEAD", "DOES_ENTITY_EXIST",
                              "IS_PED_IN_ANY_VEHICLE", "GET_ENTITY_COORDS"};

void ScriptMain(void*) {
    char dir[1024] = {};
    shvi_mod_data_dir(dir, sizeof(dir));
    if (!ReadEnabled(std::string(dir) + "notwehr.ini")) {
        Log("aus (notwehr.ini enabled=0)");
        for (;;) shvi::wait(1000);
    }
    // The host binds its native table once the game is ready: wait until every native we call exists.
    for (bool reported = false;;) {
        const char* missing = nullptr;
        for (const char* nm : kNeeds)
            if (!shvi::native_exists(nm)) {
                missing = nm;
                break;
            }
        if (!missing) break;
        if (!reported) Log("warte auf native %s", missing), reported = true;
        shvi::wait(2000);
    }
    Log("geladen v%s", kVersion);
    g_hasWit = shvi::native_exists("ARE_WITNESSES_ACTIVE");
    g_hasRec = shvi::native_exists("_CLEAR_PED_LAW_RECORDS_FOR_FACTION");
    Log("gestartet (radius %.0f m, nachlauf %u s, deckel=%d, zeugen_abfrage=%d, akten_loeschen=%d)", kRadius, kAfterMs / 1000,
        g_useCap ? 1 : 0, g_hasWit ? 1 : 0, g_hasRec ? 1 : 0);

    std::uint32_t lastScan = 0;
    bool hadPed = false;
    for (;;) {
        const std::uint32_t now = NowMs();
        if (now - lastScan >= kScanMs) {
            lastScan = now;
            const Ref me = N::PLAYER_PED_ID();
            if (Valid(me)) {
                if (!hadPed) g_lastWanted = N::GET_PLAYER_WANTED_LEVEL(me);  // an existing star is not a new one
                hadPed = true;
                Scan(me, now);
            } else if (hadPed) {
                hadPed = false;
                Reset("kein spieler");
            }
        }
        shvi::wait(0);
    }
}

}  // namespace

extern "C" SHVI_PLUGIN_EXPORT int shvi_plugin_load(const shvi_api* a) {
    if (!a || a->abi_major != SHVI_ABI_MAJOR || !a->log || !a->script_register || !a->script_wait) return SHVI_E_ABI_MISMATCH;
    shvi::api() = a;
    Log("load ABI %u.%u", a->abi_major, a->abi_minor);
    return a->script_register(SHVI_THIS_MODULE, ScriptMain, nullptr);
}
