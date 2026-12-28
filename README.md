# Pērkons HD-01 — travaux de mods (MatthCrn)

Sources et patchs des modifications réalisées sur une base officielle Pērkons HD-01
**1.3.0** avec le framework `kiteless/perkons-re` et les dépôts de mods
`kiteless/perkons-re-mods`, `remixed123/perkons-re-mods`,
`frankoooooooo/perkons-re-mods`.

**Images officielle 1.3.0 non redistribuée.** Ce dépôt publie uniquement des
firmwares non officiels compilés et des patchs sources.

## État du dépôt

- Dernière **image compilée publiée ici** : `mm-snare26` dans `firmware/`.
- Contient **tout ce qui est décrit ci-dessous**, y compris Snare Lab.

### Image compilée publiée

- Fichier : `firmware/perkons_v1.3.0-0-force.img`
- Tag : **`mm-snare26`**
- Taille : 1 084 820 octets
- SHA-256 : `130997F37C699DBEE53A2CD5928E634C29100DF130ACEC0AA6592439595294A0`
- CRC M4/M7 vérifiés au build.

Firmware **non officiel**, dérivé de la version officielle Pērkons HD-01 1.3.0.
Non affilié à Erica Synths. Sauvegarder la carte SD avant de flasher.

---

## RÉCAPITULATIF DES 14 MOTEURS (page engine)

Colonnes 1 à 14 du build `mm-snare26`. Cliquez le nom de chaque moteur pour son
guide d’utilisation.

| Colonne | Moteur | Rôle | Guide |
|---|---|---|---|
| 1 | Stock 1 | Fold Drum 1 / Wavetable / Simple | [voice-map](https://github.com/kiteless/perkons-re/blob/main/docs/voice-map.md) |
| 2 | Stock 2 | Fold Drum 2 / Wavetable / Complex | [voice-map](https://github.com/kiteless/perkons-re/blob/main/docs/voice-map.md) |
| 3 | Stock 3 | Resonant drums / Slap / Karplus–Chord | [voice-map](https://github.com/kiteless/perkons-re/blob/main/docs/voice-map.md) |
| 4 | Stock 4 | Noise hat / Noise–tone / Acoustic hats | [voice-map](https://github.com/kiteless/perkons-re/blob/main/docs/voice-map.md) |
| 5 | [Step Sampler](https://github.com/kiteless/perkons-re-mods/blob/main/voice-step-sampler/README.md) | voix sample — FWD, SAMPLE MAP, ROLL ; MODE attack / start | [guide](https://github.com/kiteless/perkons-re-mods/blob/main/voice-step-sampler/README.md) |
| 6 | [Stone](https://github.com/kiteless/perkons-re-mods/blob/main/voice-stone/README.md) | pad en quintes + tape delay synchronisé | [guide](https://github.com/kiteless/perkons-re-mods/blob/main/voice-stone/README.md) |
| 7 | [Zibens](https://github.com/kiteless/perkons-re-mods/blob/main/voice-zibens/README.md) | saw résonant, PWM, sinus wavefolded | [guide](https://github.com/kiteless/perkons-re-mods/blob/main/voice-zibens/README.md) |
| 8 | [3 OH](https://github.com/remixed123/perkons-re-mods/blob/main/voice-3-oh/README.md) | voix acid / filtre diode ladder | [guide](https://github.com/remixed123/perkons-re-mods/blob/main/voice-3-oh/README.md) |
| 9 | [Akords](https://github.com/remixed123/perkons-re-mods/blob/main/voice-akords/README.md) | synthé d’accords et progressions | [guide](https://github.com/remixed123/perkons-re-mods/blob/main/voice-akords/README.md) |
| 10 | [Kick Lab](https://github.com/remixed123/perkons-re-mods/blob/main/voice-kick-lab/README.md) | kick synthétique (corps, drive, delay, bruit) | [guide](https://github.com/remixed123/perkons-re-mods/blob/main/voice-kick-lab/README.md) |
| 11 | [Synth Lab](https://github.com/remixed123/perkons-re-mods/blob/main/voice-synth-lab/README.md) | synthé mono 3 oscillateurs, presets | [guide](https://github.com/remixed123/perkons-re-mods/blob/main/voice-synth-lab/README.md) |
| 12 | [Plauksta](https://github.com/frankoooooooo/perkons-re-mods/blob/main/voice-plauksta/README.md) | congas, membrane, tabla | [guide](https://github.com/frankoooooooo/perkons-re-mods/blob/main/voice-plauksta/README.md) |
| 13 | [Zvargulis](https://github.com/frankoooooooo/perkons-re-mods/blob/main/voice-zvargulis/README.md) | hi-hats 808 / 909 / CR-78 | [guide](https://github.com/frankoooooooo/perkons-re-mods/blob/main/voice-zvargulis/README.md) |
| 14 | [Snare Lab](voice-snare-lab/README.md) | 3 samples — DRY / DUB / ROLL | [guide](voice-snare-lab/README.md) |

Pour choisir un moteur : **KIT + MOD** ouvre la page engine, puis appuyer sur la
colonne du moteur dans la rangée de la voix. Voir le [guide voice-map](https://github.com/kiteless/perkons-re/blob/main/docs/voice-map.md).

---

## STEP SAMPLER — état final

### Modes et transposition

- **ALGO (switch du haut) : 1 = FWD, 2 = SAMPLE MAP (un sample par note), 3 = ROLL**.
  En ALGO 1 ou 3 : mode chromatique, la note enregistrée transpose le sample (note
  36 = référence, un demi-ton par écart).
- **ALGO 2 = sample map** : les notes 37 à 100 choisissent directement les samples
  1 à 64 ; ces notes ne transposent pas le sample. La note 36 et les notes hors
  plage gardent le sample du pas ou de la piste. Le sample choisi joue entier, une fois.
  Le sample choisi est **gravé dans le pas** (choix du pas + note ramenée à 36) dès
  que ALGO 2 voit la note : en repassant ALGO 1 ou 3, le même sample rejoue au même
  pitch au lieu d’être transposé.
- **MODE (switch du bas) = PARAM2 seulement** : 1 = ATTACK, 2 = START (point de
  départ), 3 = ATTACK (comme 1). Le MODE ne choisit plus le sample.
- La note de déclenchement est portée par le canal séparé `hit_note` (M4 → M7),
  et non par le champ `note` de la voix, qui peut être périmé. Une note
  enregistrée dans le séquenceur est donc relue par la voix Step Sampler.
- **Le MODE physique gagne** pour attack/start : les locks MODE laissés dans un pas
  sont ignorés. Le sample map dépend d’ALGO (ses locks ALGO restent actifs).
- **SLICE et GRAINS sont retirés des switches**. Plus de cues ni de découpage, et
  plus de lecture granulaire sur ALGO 2.
- **En ROLL (ALGO 3)**, le premier trigger lance un délai de 4 pas (5 → 9 → 13 → 1) ;
  les triggers du séquenceur sont ensuite ignorés, PARAM2 raccourcit le délai et
  STOP coupe le roll.

### Samples et choix

- Chaque pas peut jouer son propre sample ; le choix d’un sample sur un pas
  **ne modifie plus le sample de piste**.
- **TRIGGER tenu + SHUFFLE** ouvre le choix du sample de piste.
- Le choix de sample est conservé avec le kit ; celui d’un pas avec le pattern.
- **Save-as** d’un kit ou d’un pattern copie les choix de samples courants.
- **CLEAR + trigger** efface aussi les choix de samples et l’état runtime
  Step Sampler du kit/pattern concernés.
- Un kit ou un pattern sans record Step Sampler (ancien stock) utilise les
  valeurs par défaut : sample 1 et pas = sample de piste. Les choix hors bornes
  sont rejetés.
- **REC + bouton sample dans SHUFFLE** écrit le sample choisi dans le pas courant
  (note 37–100, step ON, vélocité 127) et écrit aussi le choix par pas.
  Ces notes ne choisissent un sample qu’en **ALGO 2** ; en ALGO 1 ou 3, elles
  transposent le sample choisi.
  Arrêté : jump direct au pas écrit ; en lecture : pas courant avec arrondi au
  demi-pas. Les flags REC clavier/MIDI sont pris en compte.
- L’audition SHUFFLE joue le sample du bouton sans modifier le sample de piste.

### Moteur

- **RAW automatique** au chargement : TUNE centre, DECAY hold, PARAM1 propre,
  PARAM2 instantané ; chaque knob reprend la main dès qu’il est bougé.
- Snapshot RAM des réglages par kit/voix, copié en save-as. Il n’est **pas**
  persistant au redémarrage.
- Anti-clic au retrigger : micro-crossfade de **1 ms**.
- ALGO 2 : la note choisit le sample, qui joue entier une fois. PARAM2 = attaque
  en MODE 1/3, point de départ en MODE 2.

### Tests Step Sampler

- Les deux suites Step Sampler : **47/47 OK**.
- Couverture ajoutée : ALGO 2 note 37 → sample 1 et note 38 → sample 2, lecture
  une fois, MODE 2 = start point en sample map, MODE 3 = attack sans mapping,
  conservation du sample en ALGO 1 après un mapping ALGO 2, note chromatique hors
  ALGO 2, priorité du MODE physique, choix pas → piste via
  TRIGGER+SHUFFLE, save-as, records stock absents/hors bornes, CLEAR+trigger.

---

## JUMP RECORD — bloc explicatif

Quand le séquenceur est **arrêté** :

1. Activer **REC**.
2. Jouer une **note MIDI** ou appuyer sur un **trigger clavier**.
3. Le pas courant est enregistré (note, vélocité, step allumé).
4. Le curseur avance alors au pas suivant ; arrivé à 16, il revient au début
   (**wrap 16**).

Le JUMP REC ne se déclenche pas sur une combinaison de touches : il faut un vrai
trigger ou une note MIDI. Il est implémenté dans
`work/mods/kiteless/off-grid/src/m4/record.c` et couvert par
`off-grid/tests/test_record.py`.

En marche, le même geste REC + trigger/MIDI continue à enregistrer sur le
lecteur normal (pas courant; arrondi demi-pas). Le JUMP REC est réservé au
séquenceur arrêté.

---

## SNARE LAB — voix sample de la voice map (slot 14)

Snare Lab est un moteur custom de la voice map. Il remplace les voix
synthétiques précédentes par **trois samples courts embarqués** :

| MODE (switch du bas) | Sample |
|---|---|
| 1 | Clap |
| 2 | Rim |
| 3 | Snare |

### ALGO (switch du haut)

- **1 = DRY** : lecture normale du sample.
- **2 = DUB** : le hit et **3 échos décroissants** à 100 ms, sans repitch ni
  filtre caché.
- **3 = ROLL** : les quatre premiers coups sont régulièrement espacés d’un
  temps (4 pas). Un clap déclenché sur le pas 5 sonne donc **5 → 9 → 13 → 1**.
  Après le premier trigger, les re-triggers du séquenceur sont ignorés tant que
  le roll tourne : ils ne rejouent plus de clap parasite. Le roll n’accélère
  pas tout seul. **PARAM2 raccourcit le délai** (4 pas à gauche → environ
  1/64 à droite), donc l’accélération vient uniquement du knob. **STOP coupe
  le roll** ; le trigger suivant après l’arrêt peut en redémarrer un.

### Contrôles

- **TUNE** : vitesse/hauteur du sample.
- **DECAY** : enveloppe de sortie (à fond à droite = pas d’enveloppe en plus).
- **PARAM1 = TONE** : filtre passe-bas, ouvert à droite.
- **PARAM2 = SNAP + DRIVE + volume** en ALGO 1/2 : attaque douce → instantanée,
  overdrive doux et gain ×1 à ×1,75.
- En ALGO 3, **PARAM2 = longueur du délai** : plus à droite, plus court et plus
  rapide.

Le moteur a démarré en synthèse puis a été remplacé par ce lecteur de samples
(12 kHz, mono 16 bits ; Clap 0,48 s, Rim 0,40 s, Snare 0,24 s). Le code Snare
Lab est publié dans `voice-snare-lab/` ; l’ancien bug de lecteur muet venait de
`sm_pos` déclaré `uint32_t` au lieu de `float` — corrigé.

> **Samples inclus et renommés.** Les trois échantillons sont publiés sous les
> noms neutres **Clap, Rim et Snare**, avec l’autorisation de leur fournisseur.
> Le header est dans `voice-snare-lab/src/m7/snare_samples.h` ; le générateur
> (`voice-snare-lab/tools/make_snare_samples.py`) permet de les reconstruire.

---

## AUTRES CORRECTIFS LIVRÉS

### Voice map et moteurs custom

- `vm_note[4]` + `pk_vm_note_for()` : la note du trigger est capturée avant le
  remap et utilisée par les 8 moteurs custom (Zibens, Akords, 3-Oh, Stone, Kick
  Lab, Synth Lab, Plauksta, Zvargulis).
- voice-3-oh : le legato/slide tient l’amplitude. **Pseudo-legato** ajouté pour
  les longues chaînes de slides : l’enveloppe de filtre est maintenue à un
  plancher audible (0,60, puis 0,85 à partir du 3e slide consécutif) au lieu de
  se fermer jusqu’au silence. Le sweep d’un slide isolé reste continu.
  **Clavier externe** : le slide n’est déclenché que par les vélocités exactes
  du séquenceur (80 ou 48) ; une vélocité MIDI quelconque < 96 ne coupe plus le
  son en faux legato.

### per-track-lfo

- Plage libre retâtelée : **0,025 Hz → 20 Hz** (avant : 0,1 → 20 Hz).
  **Bug corrigé** : le remappage s’appliquait après chaque poll RATE/WAVE/LEVEL,
  soit trois fois par tour, et l’incrément devenait négatif au minimum. Le calcul
  part maintenant de la valeur RATE et ne s’applique que lorsque ce knob bouge :
  mesuré à **0,025 Hz à 0**, 2,022 Hz à 0,1, 10,012 Hz à 0,5 et 20 Hz à 1.
- En **SYNC**, RATE couvre **1 cycle par 64 mesures au minimum** jusqu’à
  **1 cycle par mesure au maximum**, à tout tempo. À 120 BPM : 0,0078125 Hz
  au minimum et 0,5 Hz au maximum.
  **Bug corrigé** : le compteur stock levait son flag de remise à zéro de phase
  à l’ancien rythme, ce qui cassait le cycle lent. Ce flag est neutralisé pour
  les LFO remappés : la phase avance régulièrement (vérifié sur 1 000 ticks).
- Correction du figeage : le facteur /4 n’est plus appliqué à chaque passe en
  mode libre (ce qui annulait l’incrément et bloquait le LFO).
- Tests : **25/25 OK**, dont la plage RATE libre, le test que tourner WAVE ne
  rescale pas RATE, la plage SYNC 64→1 mesures à 90, 120 et 180 BPM, et la
  progression de phase sans reset.

### Grit, filtres et divers

- Les corrections du Step Sampler ci-dessus sont dans
  `patches/kiteless-mods.patch`.
- Le patch voice map est dans `patches/framework-voice-map.patch`.
- Le patch remixed123 couvre 3-O, Akords, Kick Lab et Synth Lab.
- Le patch frankoooooooo couvre Plauksta et Zvargulis.

---

## UTILISATION, MÉMOIRE ET PROCESSEUR

Ces conseils reprennent les guides **Processor & Memory** et **Troubleshooting**
intégrés à Perkons Mod Matrix Desktop.

### Construire et installer

1. Utiliser une image officielle Pērkons HD-01 **1.3.0** comme base.
2. Cocher les mods et moteurs dans **Perkons Mod Matrix Desktop**, puis **BUILD**.
   La jauge MEMORY indique ce que le build consomme ; un mod qui ne tient pas ne
   peut pas être coché.
3. Flasher l’image générée. Le Pērkons ne change que lorsqu’une nouvelle image
   est installée : après mise à jour d’un mod, rebuild et réinstalle.

### Mémoire (gérée par le Mod Matrix)

| Zone | Contenu | Place pour les mods |
|---|---|---:|
| MAIN | mémoire rapide du processeur de panneau : effets, pages, état | ~64 Ko |
| VOICE | mémoire du processeur son : moteurs | ~76 Ko |
| STORE | réglages et données sauvegardés avec kits/patterns | ~111 Ko |
| FLASH | code des mods | 128 Ko M7 + 256 Ko M4 |

Un moteur installé mais non choisi sur une voix ne consomme **pas de processeur** ;
il prend seulement de la mémoire. Les moteurs se choisissent par kit.

### Processeur (à gérer par l’utilisateur)

Le processeur son calcule d’abord **voix 3 et 4**, puis **voix 1 et 2**. Une surcharge
se manifeste d’abord par du crackle sur **voix 1 ou 2 seulement**.

- Voix 1/2 : moteurs officiels et moteurs légers ; au plus **un** moteur moyen/lourd.
- Voix 3/4 : mettre les moteurs moyens/lourds (Akords, Synth Lab, Kick Lab avec
  effets, Step Sampler).
- Éviter deux lourds sur 1/2 et quatre lourds en même temps. Le **planner** de
  l’app permet de tester un kit.
- Un crackle sur sons tenus très forts qui disparaît en baissant LEVEL/MASTER ou
  le compresseur est une saturation de sortie analogique, pas une surcharge CPU.

### Dépannage rapide

- **Mod impossible à cocher** : manque de mémoire ou conflit de boutons — le Mod
  Matrix indique quoi retirer.
- **Délai > 1 minute au démarrage** avec un dossier `Samples` à la racine de la SD
  contenant plus de 3 fichiers : firmware sans Step Sampler. Retirer/renommer le
  dossier ou inclure Step Sampler dans le build.
- **App Windows ne démarre pas** : extraire le ZIP puis lancer l’exe depuis le
  dossier extrait ; si Windows SmartScreen avertit, *More info* → *Run anyway*.
- **Premier lancement sans réseau** : le premier démarrage de l’app a besoin
  d’Internet ; ensuite elle utilise les guides/pages de la dernière visite.
- Problème d’app : journal `%LOCALAPPDATA%\PerkonsModMatrix\launcher.log` et
  [issues Mod Matrix](https://github.com/remixed123/modmatrix-desktop/issues).

Guide complet dans l’app : onglets **USER GUIDES**, **PROCESSOR & MEMORY** et
**TROUBLESHOOTING**.

---

## BUGS ET LIMITES CONNUS — état `mm-snare26` (28 décembre 2026)

Liste des points **encore ouverts ou non validés** à cette date. Les corrections
déjà livrées ne sont pas comptées comme bugs actifs (voir le rappel en fin de
section).

### Limites fonctionnelles

| Sujet | État | Détail |
|---|---|---|
| Reset du LFO au rebouclage | **non implémenté** | Pas encore de choix par kit « reset LFO ON / OFF » sauvegardé. Le LFO suit toujours le comportement stock (reset au reset transport et au chargement d’un kit avec SYNC). |
| LFO — recalage de phase en SYNC | **limite connue** | Le reset de phase stock est désactivé, sinon il recadre le cycle lent au mauvais moment. Le LFO reste à la bonne fréquence (64 → 1 mesures), mais sa phase n’est plus recalée sur les temps forts ; le RESET transport/kit la remet à zéro. |
| 3 OH — refonte de MODE | **non faite** | MODE reste waveform : 1 = saw, 2 = square, 3 = pulse étroit. Les options SUB / 5TH proposées ne sont pas dans ce build. |
| CHAIN RECORD | **absent du build** | Plusieurs tentatives n’ont jamais été validées. Le CLEAR de piste sur tous les patterns d’une chaîne n’est pas implémenté. Voir « À NE PAS RÉINTÉGRER ». |
| Step Sampler — snapshot RAM | **limite connue** | Le snapshot des réglages par kit/voix est en RAM et n’est **pas persistant au redémarrage** ; il est copié au save-as. Les choix de samples et les records sont, eux, sauvegardés. |

### Non validé sur la machine

- **Plauksta et Zvargulis** : construits et testés en émulateur, pas encore
  entendus ni essayés sur matériel.
- **off-grid** : rotation/copie des pas non testée sur une unité.
- **Image `mm-snare26` en général** : validée par les tests émulateur ; pas de
  validation matérielle exhaustive de tous les moteurs et réglages.

### Corrigés, donc plus des bugs actifs

- 3 OH : faux slides au clavier externe (seules les vélocités exactes 80/48
  déclenchent un slide) ; longue chaîne de slides qui éteignait le filtre.
- LFO FREE : minimum 0,025 Hz réellement atteint (l’incrément n’est plus
  retransformé trois fois par tour, ni négatif).
- LFO SYNC : plage 1 cycle/64 mesures → 1 cycle/mesure, reset de phase stock
  neutralisé.
- Step Sampler : **ALGO 2 = SAMPLE MAP** (un sample par note), GRAINS retiré,
  MODE 3 redevient attack, MODE 2 = point de départ.
- Step Sampler : un mapping ALGO 2 est gravé dans le pas (sample du pas + note 36) ;
  repasser en ALGO 1 ou 3 rejoue le même sample au même pitch.

---

## À NE PAS RÉINTÉGRER

**CHAIN RECORD** : plusieurs tentatives (cache RAM, autosave, etc.) n’ont jamais
été validées. Le code n’est plus sélectionné dans le build et n’est pas dans
`mm-snare26`. Le CLEAR de piste sur tous les patterns d’une chaîne n’est pas
implémenté.

---

## APPLICATION DES PATCHS

Depuis un clone de chaque dépôt à la version 1.3.0 :

```sh
cd perkons-re
git apply ../patches/framework-voice-map.patch

cd ../perkons-re-mods-kiteless
git apply ../patches/kiteless-mods.patch

cd ../perkons-re-mods-remixed123
git apply ../patches/remixed123-mods.patch

cd ../perkons-re-mods-frankoooooooo
git apply ../patches/frankoooooooo-mods.patch
```

Les patchs de ce dépôt ont été régénérés le 2026-12-28 depuis l’état de travail
final Step Sampler / voice map / LFO / JUMP REC. `dev/build_fixed.py` et
`dev/last-build.json` correspondent au build `mm-snare26` ; pour reconstruire
Snare Lab, commence par générer `voice-snare-lab/src/m7/snare_samples.h` avec
tes propres fichiers WAV (voir `voice-snare-lab/README.md`). Le fichier
`perkons-repo.json` déclare le dépôt comme source du mod `voice-snare-lab`.

## Licence

Les patchs modifient des projets tiers ; se référer aux licences des dépôts
d’origine. Les images firmware officielles ne sont pas redistribuées ici.
L’image compilée publiée `mm-snare26` (firmware non officiel dérivé de la 1.3.0)
est fournie à titre expérimental.
