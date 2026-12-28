# Pērkons HD-01 — travaux de mods (MatthCrn)

Sources et patchs des modifications réalisées sur une base officielle Pērkons HD-01
**1.3.0** avec le framework `kiteless/perkons-re` et les dépôts de mods
`kiteless/perkons-re-mods`, `remixed123/perkons-re-mods`,
`frankoooooooo/perkons-re-mods`.

**L’image compilée non officielle `mm-shrec3` est publiée dans `firmware/` ; l’image officielle 1.3.0 n’est pas incluse.**

## Dernière image testable

Tag : **`mm-shrec3`** — base stable `mm-audit` + réglages LFO étendus +
enregistrement de samples depuis la page SHUFFLE.

### Image compilée

- Fichier : `firmware/perkons_v1.3.0-0-force.img`
- Tag : `mm-shrec3`
- Taille : 1 053 992 octets
- SHA-256 : `3F053741A7A722D3B6EF852ABC6A60A6574F046204430BD7DE7D8BE232FB8725`

Firmware **non officiel**, dérivé de la version officielle Pērkons HD-01 1.3.0.
Non affilié à Erica Synths. Sauvegarder la carte SD avant de flasher.

## Modifications incluses

### Voice Step Sampler

- MODE 3 = un sample par note (notes 37–100 → samples 1–64).
- MODE 1/2 chromatiques ; MODE 3 lit le sample entier une seule fois.
- PARAM2 = attaque en MODE 1/3, START en MODE 2.
- SLICE supprimé.
- Le switch MODE physique est prioritaire sur les locks MODE.
- CLEAR + trigger nettoie aussi les choix de samples et l’état de lecture Step Sampler.
- Save-as de kit/pattern copie les choix de samples courants.
- Choix de sample par pas : toucher un pas tenu ne modifie plus le sample de piste.
- TRIGGER tenu + SHUFFLE = choix du sample de piste.
- RAW automatique au chargement (TUNE centre, DECAY hold, PARAM1 propre, PARAM2 instantané),
  libéré knob par knob.
- Snapshot RAM des 4 réglages par kit/voix (pas persistant au redémarrage).
- Anti-clic au retrigger : micro-crossfade de 1 ms.
- Audition des 64 samples dans SHUFFLE : joue le sample du bouton, sans modifier la piste.
- **REC + bouton sample dans SHUFFLE** : écrit ce sample dans le pas courant
  (note 37–100, step ON, vélocité 127) ; arrêté = direct jump, en lecture = pas courant
  avec arrondi au demi-pas. Les flags REC des notes clavier/MIDI sont pris en compte.

### Voice map et moteurs custom

- Note du trigger fiable `vm_note` / `pk_vm_note_for()` pour les 8 moteurs custom
  (Zibens, Akords, 3-Oh, Stone, Kick Lab, Synth Lab, Plauksta, Zvargulis).
- voice-3-oh : legato/slide tient l’amplitude au lieu de s’éteindre.

### Off-grid

- JUMP REC : séquenceur arrêté + REC, un trigger/MIDI note écrit le pas courant puis avance
  le curseur (wrap 16). Les combinaisons de touches sont ignorées.

### LFO (mod per-track-lfo)

- Plage libre retâlée : **0,025 Hz → 20 Hz** (avant : 0,1 → 20 Hz).
- En SYNC : taux divisé par 4.
- Correction : le facteur n’est plus appliqué à chaque passe en mode libre
  (sinon l’incrément s’annulait et le LFO se figeait).

### Tests

- 470 tests OK sur la campagne d’audit ; 9 anciens tests Step Sampler obsolètes
  (SLICE, ancienne logique de choix de sample), 1 erreur de harnais Windows.
- per-track-lfo : 21/22 (le test « identique au stock » échoue volontairement).
- Les builds et CRC M4/M7 sont vérifiés.

## Non inclus / non fonctionnel

- **CHAIN RECORD** : plusieurs tentatives (cache RAM, autosave de pattern, etc.)
  n’ont pas été validées. Aucun de ces essais n’est dans `mm-shrec3`.
- CLEAR de piste sur tous les patterns d’une chaîne : non implémenté.

## Application des patchs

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

La sélection de build utilisée est dans `dev/last-build.json`.
Le script `dev/build_fixed.py` est celui qui a construit `mm-shrec3`.

## Licence

Les patchs modifient des projets tiers ; se référer aux licences des dépôts d’origine.
Les images firmware officielles ne sont pas redistribuées ici. L’image compilée `mm-shrec3`
(firmware non officiel dérivé de la 1.3.0) est publiée dans `firmware/` à titre expérimental.
