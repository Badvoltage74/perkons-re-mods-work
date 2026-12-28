# Pērkons HD-01 — travaux de mods (MatthCrn)

Sources et patchs des modifications réalisées sur une base officielle Pērkons HD-01
**1.3.0** avec le framework `kiteless/perkons-re` et les dépôts de mods
`kiteless/perkons-re-mods`, `remixed123/perkons-re-mods`,
`frankoooooooo/perkons-re-mods`.

**Images officielle 1.3.0 non redistribuée.** Ce dépôt publie uniquement des
firmwares non officiels compilés et des patchs sources.

## État du dépôt

- Dernier **binaire publié ici** : `mm-shrec3` dans `firmware/`.
- Dernier **build de travail local** : `mm-snare19` (inclut aussi Snare Lab et ses
  samples locaux ; ce binaire **n’est pas publié dans ce dépôt**, voir plus bas).

### Image compilée publiée

- Fichier : `firmware/perkons_v1.3.0-0-force.img`
- Tag : `mm-shrec3`
- Taille : 1 053 992 octets
- SHA-256 : `3F053741A7A722D3B6EF852ABC6A60A6574F046204430BD7DE7D8BE232FB8725`

### Dernier build local (non publié)

- Tag : **`mm-snare19`**
- Taille : 1 083 984 octets
- SHA-256 : `FA9491D64FDB2F3182AB6C3E7308233854D57C2F60E4A43D183D2311B41FF507`
- Contient **tout ce qui est décrit ci-dessous**, y compris Snare Lab.
- CRC M4/M7 vérifiés au build.

Firmware **non officiel**, dérivé de la version officielle Pērkons HD-01 1.3.0.
Non affilié à Erica Synths. Sauvegarder la carte SD avant de flasher.

---

## STEP SAMPLER — état final

### Modes et transposition

- **MODE position 1 = ATTACK** et **position 2 = START** : mode chromatique.
  La note transposée est celle du trigger/step enregistré ; la note 36 est la
  référence (un demi-ton par écart de note).
- **MODE position 3 = sample map** : les notes 37 à 100 choisissent directement
  les samples 1 à 64 ; ces notes ne transposent pas le sample. La note 36 et les
  notes hors plage gardent le sample du pas ou de la piste.
- La note de déclenchement est portée par le canal séparé `hit_note` (M4 → M7),
  et non par le champ `note` de la voix, qui peut être périmé. Une note
  enregistrée dans le séquenceur est donc relue par la voix Step Sampler.
- **Le MODE physique gagne** : les locks MODE laissés dans un pas sont ignorés.
  On ne reste pas bloqué dans l’ancien mappage après un changement de switch.
- **SLICE est supprimé**. Il n’y a plus de cues ni de découpage en parts égales.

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
  Arrêté : jump direct au pas écrit ; en lecture : pas courant avec arrondi au
  demi-pas. Les flags REC clavier/MIDI sont pris en compte.
- L’audition SHUFFLE joue le sample du bouton sans modifier le sample de piste.

### Moteur

- **RAW automatique** au chargement : TUNE centre, DECAY hold, PARAM1 propre,
  PARAM2 instantané ; chaque knob reprend la main dès qu’il est bougé.
- Snapshot RAM des réglages par kit/voix, copié en save-as. Il n’est **pas**
  persistant au redémarrage.
- Anti-clic au retrigger : micro-crossfade de **1 ms**.
- Mode 3 : attaque réglée par PARAM2 ; le sample entier joue une fois.
- PARAM2 = attaque en MODE 1/3, point de départ en MODE 2.

### Tests Step Sampler

- `test_step_sampler` : **33/33 OK**
- `test_step_sampler_extras` : **12/12 OK** (après nettoyage des 9 échecs de
  tests hérités de l’ancienne sémantique SLICE)
- Couverture ajoutée : note chromatique, note 37 → sample 1, priorité du MODE
  physique, choix pas → piste via TRIGGER+SHUFFLE, save-as, records stock
  absents/hors bornes, nettoyage CLEAR+trigger.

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
| 1 | Clap 808 |
| 2 | Rimshot 808 |
| 3 | Snare (sample Zenhiser fourni) |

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

> **Samples non publiés.** Les échantillons Clap/Rim viennent de la bibliothèque
> TR-808 locale de l’auteur et le sample Snare est un fichier Zenhiser ; ils ne
> sont pas redistribués sur GitHub. Le dépôt publie le code du moteur et un
> générateur (`voice-snare-lab/tools/make_snare_samples.py`) : fournis tes trois
> WAV pour générer `src/m7/snare_samples.h`. L’image publiée `mm-shrec3` ne les
> contient pas ; seule l’image locale `mm-snare19` les inclut.

---

## AUTRES CORRECTIFS LIVRÉS

### Voice map et moteurs custom

- `vm_note[4]` + `pk_vm_note_for()` : la note du trigger est capturée avant le
  remap et utilisée par les 8 moteurs custom (Zibens, Akords, 3-Oh, Stone, Kick
  Lab, Synth Lab, Plauksta, Zvargulis).
- voice-3-oh : le legato/slide tient l’amplitude au lieu de s’éteindre.

### per-track-lfo

- Plage libre retâtelée : **0,025 Hz → 20 Hz** (avant : 0,1 → 20 Hz).
- En **SYNC**, le taux est divisé par 4.
- Correction du figeage : le facteur /4 n’est plus appliqué à chaque passe en
  mode libre (ce qui annulait l’incrément et bloquait le LFO).
- Tests : 21/22 ; le seul échec est `test_untouched_is_stock`, qui est
  intentionnel (la plage a changé).

### Grit, filtres et divers

- Les corrections du Step Sampler ci-dessus sont dans
  `patches/kiteless-mods.patch`.
- Le patch voice map est dans `patches/framework-voice-map.patch`.
- Le patch remixed123 couvre 3-O, Akords, Kick Lab et Synth Lab.
- Le patch frankoooooooo couvre Plauksta et Zvargulis.

---

## À NE PAS RÉINTÉGRER

**CHAIN RECORD** : plusieurs tentatives (cache RAM, autosave, etc.) n’ont jamais
été validées. Le code n’est plus sélectionné dans le build et n’est pas dans
`mm-snare19`. Le CLEAR de piste sur tous les patterns d’une chaîne n’est pas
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
`dev/last-build.json` correspondent au build `mm-snare19` ; pour reconstruire
Snare Lab, commence par générer `voice-snare-lab/src/m7/snare_samples.h` avec
tes propres fichiers WAV (voir `voice-snare-lab/README.md`). Le fichier
`perkons-repo.json` déclare le dépôt comme source du mod `voice-snare-lab`.

## Licence

Les patchs modifient des projets tiers ; se référer aux licences des dépôts
d’origine. Les images firmware officielles ne sont pas redistribuées ici.
L’image compilée publiée `mm-shrec3` (firmware non officiel dérivé de la 1.3.0)
est fournie à titre expérimental.
