# Source assets

Blender sources for the radios. These files are not packed into the mod; `tools/build_models.py` builds the P3Ds, PAAs and rvmats in `addons/<component>/data/` from them (see the script's docstring and M3TR Radio Suite's `assets/README.md`, whose pipeline this is).

## Credits

All models come from Sketchfab and must be credited wherever the mod is published.

| Model | Original | Author | Licence |
| --- | --- | --- | --- |
| R-187P1 | [R-187P1 Azart - Handheald Combat Radio](https://sketchfab.com/3d-models/r-187p1-azart-handheald-combat-radio-70225bd7152645f689593ac423bbbf6b) | Unreal Nick | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| R-107 | [sovet radio](https://sketchfab.com/3d-models/sovet-radio-f162a09363f949b6b46d10ef53e78acf) | Protdj | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| R-105D | [r-105](https://sketchfab.com/3d-models/r-105-7578495be5474dd99ccdc4495453274d) | ya.babuin777 | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| R-123M | [R- 123M \| BTR- 70 Radiostation](https://sketchfab.com/3d-models/none-28cce6edcb134438b884afb2dc5c5f76) | CATholic | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |

## Layout

```text
assets/
  textures/   textures from the downloads, unchanged (glTF baseColor, metallicRoughness,
              normal, emissive; names as in the download, or prefixed with the radio
              where the download's are generic, e.g. r107_main)
  entities/   one .blend per entity; materials link ../textures relatively, nothing is packed
```

Both folders are stored with Git LFS (`git lfs install` before cloning).

## Conventions

- Real-world scale in metres, object scale applied.
- Origin at the bottom centre of the entity, resting on Z = 0.
- Front faces **+Y**, Arma's forward axis with Arma 3 Object Builder.
- Each entity file has one collection named `rusr_<entity>`, holding an empty `rusr_<entity>` that all parts are parented to.

## Entities

| File | What it is | Parts | Faces | Size W×D×H (m) |
| --- | --- | --- | --- | --- |
| `r187p1.blend` | R-187P1 handheld with its stub antenna | 6 | 5,854 | 0.071 × 0.035 × 0.267 |
| `r107.blend` | R-107 manpack, lid closed and open, no antenna | 7 | 16,549 (lid closed) | 0.219 × 0.404 × 0.329 (lid closed) |
| `r105.blend` | R-105D manpack, lid closed and open, no antenna | 10 | 21,536 (lid closed) | 0.195 × 0.435 × 0.295 (lid closed) |
| `r187p1_battery.blend` | stand-in AB-8 battery for the R-187P1, made for the mod (boxes, plain colours, no textures) | 2 | 66 | 0.071 × 0.035 × 0.072 |
| `r107_battery.blend` | stand-in pair of KNP-20 cells for the R-107, made for the mod (as `r187p1_battery`) | 2 | 216 | 0.115 × 0.055 × 0.162 |
| `r105_battery.blend` | stand-in pair of 2NKN-24 batteries for the R-105D, made for the mod (as `r187p1_battery`) | 2 | 324 | 0.090 × 0.093 × 0.172 |
| `r123m.blend` | R-123M vehicle radio, no antenna | 11 | 10,224 | 0.428 × 0.189 × 0.211 |

### R-187P1

Imported through Blender's Sketchfab integration; the download came at an arbitrary scale and was sized so the body is about 72 mm wide (the real set's width, approximate; check against reference). The parts are the download's meshes, one per material, named after what they are:

| Part | Source material | Faces | Textures |
| --- | --- | --- | --- |
| `body` | `lambert5` | 2,035 | baseColor, metallicRoughness (2048²) |
| `keypad` | `phongE3` | 1,404 | baseColor (2048²) |
| `display` | `phong3` | 2 | baseColor, emissive (2048²) |
| `connector` | `phongE5` | 1,111 | baseColor (2048²) |
| `antenna` | `phongE4` | 600 | none, near-black |
| `knob` | `phongE6` | 702 | none, black |

Changes from the download:

- `connector` (the gold antenna socket, about 1 cm across) decimated from 11,118 to 1,111 faces; it held 70% of the model's faces.
- The FBX hierarchy (empties, three extra UV maps) removed.

The download has no normal maps, and `lambert5_metallicRoughness` has the same values in roughness and metalness (both near 1), so the body comes out matte. The display's base colour already shows a lit reading; `phong3_emissive` is a plain tint and isn't used in game.

### R-107 and R-105D

Imported through Blender's Sketchfab integration; textures written out as PNG with the radio as prefix (the R-105's download calls its materials `material` to `material_3`). Both downloads show the set with its lid open, so each entity has the lid twice: `lid_closed` (the inventory and ground model) and `lid_open` (the station), the closed one turned about the hinge from the download's. The panel faces +Y; the knobs the radio window turns (`knob_channel`, `knob_volume`) and the frequency window (`dial`, the window's display region) are separate parts, cut out of the download's meshes by their loose parts.

| R-107 part | Source | Faces |
| --- | --- | --- |
| `case`, `details` | the download's two meshes (material `main`, now `r107_main`) | 6,623 / 8,538 |
| `knob_channel` | frequency-setting knob (УСТАНОВКА ЧАСТОТЫ) | 506 |
| `knob_volume` | power switch (ВЫКЛ. / ВКЛ.) | 154 |
| `dial` | frequency window with its scale | 198 |
| `lid_closed`, `lid_open` | the lid | 530 each |

| R-105D part | Source | Faces |
| --- | --- | --- |
| `case` | case (material `r105_case`) | 13,598 |
| `panel`, `body` | front panel (`r105_panel`), the radio inside (`r105_body`) | 4,612 / 732 |
| `knob_channel`, `knob_volume`, `dial` | frequency-setting knob, power switch, frequency window (blue glass, no scale) | 548 / 114 / 390 |
| `lid_closed`, `lid_open` | the lid (the open one keeps the hinge leaves) | 1,532 / 2,580 |
| `plate_closed`, `plate_open` | the lid's instruction plate (`r105_plate`) | 10 each |

Changes from the downloads:

- Scaled to about the real sets' size (R-107: radiomuseum.org, 375 × 270 × 185 mm; R-105D: Wikipedia, 365 × 385 × 230 mm). The downloads' proportions differ from those figures and were kept, so with the lid closed the models measure 404 × 219 × 329 mm (R-107) and 435 × 195 × 295 mm (R-105D), as in the table above.
- The R-107's glass over the frequency window left out: it needs a transparent texture, and the window shows its scale without it.
- FBX hierarchies and empties removed.

### R-123M

Sized to the real set's width (428 mm); the download's proportions were kept. All parts share one material, `r123m_main` (baseColor, metallicRoughness, normal).

| Part | What it is | Faces |
| --- | --- | --- |
| `case`, `screws` | the case with its panel, the panel's screws | 3,378 / 3,600 |
| `dial` | the frequency window (the window's display region) | 32 |
| `knob_channel`, `knob_volume` | the knobs the radio window turns: the preset selector (ФИКСИР. ЧАСТОТЫ / ПОДДИАПАЗОН) and the volume | 638 each |
| `knob_mode`, `knob_deviation`, `knob_antenna`, `knob_frequency`, `knob_tuning` | the other knobs, part of the picture only | 638 / 550 / 322 / 198 / 190 |
| `preset_cover` | a cover on the panel | 40 |

- The knobs' blades aren't symmetric, so `build_models.py` gives the point each one turns about (`hub`).
- The metallicRoughness texture repeats the metalness in its red channel instead of AO, so the radio has no `_as` texture.
- The base colour has the knobs' shadows baked into the panel at their modelled positions; they stay there when the radio window turns a knob.

## Promo images

`python tools/promo/build_promo.py [shot ...]` renders the Workshop preview and gallery, the README banner (`img/*.jpg`), the launcher picture (`img/picture_co.paa`) and the logo (`img/icon_ca.paa`, also `docs/icon.png` for the docs site) with Cycles, from the same entities as the models: two R-187P1s in front of the R-123M between the R-107 and R-105D with their lids open, on a dark table. The logo shows the R-187P1 alone. `tools/promo/shots.json` holds the scene layout, lights and one camera per shot; shots with a `title` get the mod name drawn on (Bahnschrift). `scene.py` is M3TR Radio Suite's, unchanged. The images are renders, not in-game footage, and the Workshop description says so. Re-run it after model changes that show in the shots.

## Candidates not used

The R-105D and R-107 came from a second search of Sketchfab (downloadable, CC BY), and so did the R-123M, added later.

- **R-159** ("R_159_Russian military radio station" by stas_rost, CC BY 4.0): no textures (material colours only) and about 218k faces; it would need a low-poly version, merged materials and a frequency-dial radio window.
- **Military Radio** (curichenkow): not a real radio. Its labels ("Р-213-67") are made up, and it is based on Simon Fuchs' paid tutorial model, whose redistribution terms are unclear.
